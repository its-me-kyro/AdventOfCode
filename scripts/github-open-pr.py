"""Preview or open a draft pull request for an already-pushed solution branch."""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
REPO_RE = r'[a-zA-Z0-9_.-]+/[a-zA-Z0-9_.-]+'
HEAD_RE = r'(?:[a-zA-Z0-9][a-zA-Z0-9-]*:)?[a-zA-Z0-9][a-zA-Z0-9_./-]*'


def title_and_body(year: int, day: int, issue: int | None) -> tuple[str, str]:
    title = f'Add {year} Day {day:02d} solutions'
    body = f"""## What changed?

Adds work for [Advent of Code {year} Day {day}](https://adventofcode.com/{year}/day/{day}).

{f'Related: #{issue}' if issue else '<!-- Add a related issue before requesting review. -->'}

## How did you test it?

<!-- Fill in the exact commands and results before requesting review. -->

- [ ] I tested the relevant fixtures and verified the website.
- [ ] I added contributor credits where applicable and kept provenance notices.
- [ ] I did not include personal input, credentials or official puzzle text.
"""
    return title, body


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo', required=True, help='target GitHub OWNER/REPO')
    p.add_argument('--head', required=True, help='pushed branch, or FORK_OWNER:BRANCH for a user fork')
    p.add_argument('--year', required=True, type=int)
    p.add_argument('--day', required=True, type=int)
    p.add_argument('--issue', type=int, help='reference (does not automatically close it)')
    p.add_argument('--apply', action='store_true', help='open a draft PR using your gh authentication')
    args = p.parse_args()
    if not re.fullmatch(REPO_RE, args.repo) or not re.fullmatch(HEAD_RE, args.head):
        p.error('provide a valid OWNER/REPO and pushed head branch')
    if not 2015 <= args.year <= datetime.now(timezone.utc).year or not 1 <= args.day <= 25:
        p.error('invalid Advent of Code year or day')
    if args.issue is not None and args.issue < 1:
        p.error('--issue must be a positive issue number')
    title, body = title_and_body(args.year, args.day, args.issue)
    if not args.apply:
        print(f'Preview for {args.repo}, using {args.head}\n\n{title}\n\n{body}')
        return
    try:
        inventory = json.loads((ROOT / 'data/released-inventory.json').read_text(encoding='utf-8'))
        if args.day > inventory['years'].get(str(args.year), 0):
            p.error('the puzzle is not in your local release inventory; finish the contribution first')
        with TemporaryDirectory(prefix='cce-pr-') as directory:
            body_file = Path(directory) / 'body.md'
            body_file.write_text(body, encoding='utf-8')
            subprocess.run(['gh', 'pr', 'create', '--repo', args.repo, '--head', args.head,
                            '--draft', '--title', title, '--body-file', str(body_file)], check=True)
    except (KeyError, OSError, subprocess.CalledProcessError, ValueError) as error:
        p.exit(1, f'Could not open the draft PR: {error}\n')


if __name__ == '__main__':
    main()
