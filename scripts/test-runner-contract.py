"""Isolated integration checks for scripts/test-solutions.py (no project writes)."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest


class RunnerContract(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory(prefix='cce-contract-')
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        real = Path(__file__).resolve().parents[1]
        (self.root / 'scripts').mkdir()
        (self.root / 'data/test-cases').mkdir(parents=True)
        self.runner = self.root / 'scripts/test-solutions.py'
        shutil.copyfile(real / 'scripts/test-solutions.py', self.runner)
        shutil.copyfile(real / 'data/guide.txt', self.root / 'data/guide.txt')
        self.ledger = self.root / 'test-ledger.json'
        self.source = '2015/day-04/part-1/python/solution.py'
        self.other = '2016/day-01/part-1/python/solution.py'
        self.write_source(self.source, 'from pathlib import Path\nprint(Path("input.txt").read_text().strip())\n')
        self.original_other = {'sha256': 'other-scope', 'status': 'sample-tested', 'message': 'previous'}
        self.ledger.write_text(json.dumps({self.other: self.original_other}))
        self.fixture = {'year': 2015, 'day': 4, 'part': 1, 'input': 'known text',
                        'expected': 'known text', 'label': 'independent test fixture'}

    def write_source(self, relative, content):
        destination = self.root / 'solutions' / relative
        destination.parent.mkdir(parents=True, exist_ok=True)
        destination.write_text(content, encoding='utf-8')
        return destination

    def fixtures(self, *values):
        (self.root / 'data/test-cases/demo.json').write_text(json.dumps(values))

    def run_cli(self, *flags, env=None):
        return subprocess.run([sys.executable, str(self.runner),
                               '--year', '2015', '--day', '4', '--ledger', str(self.ledger),
                               *flags],
                              capture_output=True, text=True, timeout=15, env=env)

    def test_selected_run_records_evidence_and_preserves_other_scope(self):
        self.fixtures(self.fixture)
        result = self.run_cli('--language', 'python', '--require-all')
        self.assertEqual(result.returncode, 0, result.stderr)
        ledger = json.loads(self.ledger.read_text())
        self.assertEqual(ledger[self.other], self.original_other)
        source = ledger[self.source]
        self.assertEqual(source['status'], 'sample-tested')
        self.assertEqual(source['sha256'], hashlib.sha256(
            (self.root / 'solutions' / self.source).read_bytes()).hexdigest())
        self.assertEqual(source['cases'][0], {
            'expected': 'known text', 'actual': 'known text', 'arguments': [],
            'fixture': 'data/test-cases/demo.json:1', 'label': 'independent test fixture',
            'input_sha256': hashlib.sha256(b'known text\n').hexdigest(),
        })

    def test_wrong_output_is_failure_and_records_actual(self):
        self.fixtures({**self.fixture, 'expected': 'different text'})
        result = self.run_cli('--language', 'python')
        self.assertEqual(result.returncode, 1, result.stdout)
        record = json.loads(self.ledger.read_text())[self.source]
        self.assertEqual(record['status'], 'failed')
        self.assertEqual(record['cases'][0]['actual'], 'known text')

    def test_duplicate_invalid_and_malformed_fixtures_do_not_touch_ledger(self):
        initial = self.ledger.read_bytes()
        trials = [
            ((self.fixture, self.fixture), 'duplicate case'),
            (({**self.fixture, 'day': 25, 'part': 2},), 'ceremonial'),
            (({**self.fixture, 'part': True},), 'invalid'),
            (({**self.fixture, 'args': 'not-a-list'},), 'args must be an array'),
            (({**self.fixture, 'bad_field': 'unexpected'},), 'documented fields'),
        ]
        for rows, expected in trials:
            with self.subTest(expected=expected):
                self.fixtures(*rows)
                result = self.run_cli('--list-fixtures')
                self.assertEqual(result.returncode, 2, result.stdout)
                self.assertIn(expected, result.stderr)
                self.assertEqual(self.ledger.read_bytes(), initial)

    def test_toolchain_unavailable_is_not_counted_as_fresh(self):
        relative = '2015/day-04/part-1/rust/solution.rs'
        path = self.write_source(relative, 'fn main() {}\n')
        previous = {'sha256': hashlib.sha256(path.read_bytes()).hexdigest(),
                    'status': 'sample-tested', 'message': 'old sample result'}
        self.ledger.write_text(json.dumps({self.other: self.original_other, relative: previous}))
        self.fixtures(self.fixture)
        result = self.run_cli('--language', 'rust', '--require-all',
                              env={**os.environ, 'PATH': str(self.root / 'not-present')})
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn('Current run: untested=1', result.stdout)
        latest = json.loads(self.ledger.read_text())[relative]
        self.assertEqual(latest['last_attempt']['reason'], 'toolchain-unavailable')
        self.assertIn('Historical result; not rerun', latest['message'])
        path.write_text('fn main() { /* changed */ }\n')
        result = self.run_cli('--language', 'rust', '--require-all',
                              env={**os.environ, 'PATH': str(self.root / 'not-present')})
        self.assertEqual(result.returncode, 1, result.stdout)
        latest = json.loads(self.ledger.read_text())[relative]
        self.assertEqual(latest['status'], 'untested')
        self.assertEqual(latest['reason'], 'toolchain-unavailable')


if __name__ == '__main__':
    unittest.main()
