"""Build a distribution ZIP only after strict content, runtime-evidence, and browser gates pass."""
from __future__ import annotations

import argparse
from datetime import date
from functools import partial
from hashlib import sha256
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
import json
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory
from threading import Thread
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parents[1]
ROOT_FILES = ('index.html', 'LICENSE', 'README.md', 'MAINTENANCE.md',
              'CHANGELOG.md', 'CONTRIBUTING.md', 'CONTRIBUTORS.md',
              'GITHUB_SETUP.md', '.gitignore', '.nojekyll', 'version.json')
SOURCE_DIRS = ('assets', 'data', 'scripts', 'solutions', 'source-original', '.github')
FORBIDDEN_DIRS = {'.git', '__pycache__', 'node_modules', 'venv', '.venv',
                  'checkpoints', 'toolchain', 'logs', 'dist'}
FORBIDDEN_BASENAMES = {'input.txt', 'inputs.txt', 'personal-input.txt', '.env',
                       'credentials.json', 'secrets.json', 'github-token.txt'}


def execute(args, env=None):
    run = subprocess.run(args, cwd=ROOT, env=env, text=True,
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         check=False)
    print(run.stdout, end='')
    if run.returncode:
        raise SystemExit(f'Release stopped: {args[0]} {args[1]} exited {run.returncode}')
    return run.stdout


class QuietHandler(SimpleHTTPRequestHandler):
    def log_message(self, format, *args):
        pass


def browser_check(chromium, python):
    handler = partial(QuietHandler, directory=str(ROOT))
    with ThreadingHTTPServer(('127.0.0.1', 0), handler) as server:
        thread = Thread(target=server.serve_forever, daemon=True)
        thread.start()
        env = {**os.environ, 'CCE_TEST_URL':
               f'http://127.0.0.1:{server.server_address[1]}/index.html'}
        if chromium:
            env['CHROMIUM_PATH'] = str(chromium.resolve(strict=True))
        try:
            report = execute([python, 'scripts/test-browser.py'], env)
            required = ('PASS ZIP', 'PASS exact browser clipboard contents',
                        'individual code views', 'PASS credits')
            if not all(marker in report for marker in required):
                raise SystemExit('Release stopped: browser evidence is incomplete.')
            return report
        finally:
            server.shutdown()
            thread.join()


def source_files():
    for name in ROOT_FILES:
        path = ROOT / name
        if not path.is_file() or path.is_symlink():
            raise SystemExit(f'Release stopped: required root file missing: {name}')
        yield path
    for directory in SOURCE_DIRS:
        hive = ROOT / directory
        if not hive.is_dir() or hive.is_symlink():
            raise SystemExit(f'Release stopped: required directory missing: {directory}')
        for path in sorted(hive.rglob('*')):
            rel = path.relative_to(ROOT)
            if set(rel.parts) & FORBIDDEN_DIRS or path.suffix in {'.pyc', '.pyo'}:
                continue
            if path.is_symlink():
                raise SystemExit(f'Release stopped: unexpected symbolic link: {rel}')
            if not path.is_file():
                continue
            if (path.name.casefold() in FORBIDDEN_BASENAMES or path.name.casefold().startswith('.env.')
                    or path.suffix.casefold() in {'.pem', '.key'}):
                raise SystemExit(f'Release stopped: remove or review potentially private file {rel}')
            yield path


def put_entry(archive, name, content, updated):
    entry = ZipInfo(name, (updated.year, updated.month, updated.day, 0, 0, 0))
    entry.compress_type = ZIP_DEFLATED
    entry.create_system = 3
    entry.external_attr = 0o644 << 16
    archive.writestr(entry, content, compresslevel=9)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output-dir', type=Path, required=True)
    cli.add_argument('--chromium', type=Path)
    cli.add_argument('--python', default=os.sys.executable)
    opt = cli.parse_args()
    version = json.loads((ROOT / 'version.json').read_text(encoding='utf-8'))
    name = version.get('display', '')
    if not re.fullmatch(r'\d{2}\.\d+(?:\.\d+)?', name):
        raise SystemExit('Release stopped: invalid release tag.')
    updated = date.fromisoformat(version['updated'])
    execute(['node', 'scripts/build.mjs'])
    structure = execute(['node', 'scripts/check.mjs', '--complete'])
    structure += execute(['node', 'scripts/test-credits.mjs'])
    structure += execute([opt.python, 'scripts/github-automation-test.py'])
    payload = {path.relative_to(ROOT).as_posix(): path.read_bytes()
               for path in sorted(source_files())}
    browser = browser_check(opt.chromium, opt.python)
    after_browser = {path.relative_to(ROOT).as_posix(): path.read_bytes()
                     for path in sorted(source_files())}
    if payload != after_browser:
        raise SystemExit('Release stopped: files changed during browser verification.')
    ledger = json.loads(payload['data/code-tests.json'])
    passing = sum(v.get('status') == 'sample-tested' for key, v in ledger.items()
                  if f'solutions/{key}' in payload)
    test_cases = sum(len(v.get('cases', [])) for key, v in ledger.items()
                     if f'solutions/{key}' in payload and v.get('status') == 'sample-tested')
    payload['VALIDATION.md'] = (
        f'# Validation — {name} ({updated.isoformat()})\n\n'
        f'{passing} ledger entries have passing sample/custom evidence '
        f'with {test_cases} recorded test cases. '
        'These are not personalized answers.\n\n'
        '## Build and strict coverage\n\n'
        f'\x60\x60\x60text\n{structure.rstrip()}\n\x60\x60\x60\n\n'
        '## Browser entry point and downloads\n\n'
        f'\x60\x60\x60text\n{browser.rstrip()}\n\x60\x60\x60\n'
    ).encode('utf-8')
    payload['SHA256SUMS.txt'] = ''.join(
        f'{sha256(data).hexdigest()}  {relative}\n'
        for relative, data in sorted(payload.items())
    ).encode('utf-8')
    opt.output_dir.mkdir(parents=True, exist_ok=True)
    target = opt.output_dir / f'Christmas-Code-Express-v{name}.zip'
    with TemporaryDirectory(dir=opt.output_dir) as tmp:
        candidate = Path(tmp) / target.name
        with ZipFile(candidate, 'w') as archive:
            for relative, data in sorted(payload.items()):
                put_entry(archive, relative, data, updated)
        with ZipFile(candidate) as archive:
            if archive.testzip() is not None or set(archive.namelist()) != set(payload):
                raise SystemExit('Release stopped: ZIP manifest or CRC check failed.')
            if any(archive.read(relative) != data for relative, data in payload.items()):
                raise SystemExit('Release stopped: package contents differ from the verified files.')
        if target.exists():
            raise SystemExit(f'Release stopped: {target.name} already exists; use a version bump.')
        candidate.replace(target)
    print(f'{target.name}: {target.stat().st_size} bytes; SHA-256 {sha256(target.read_bytes()).hexdigest()}')


if __name__ == '__main__':
    main()

