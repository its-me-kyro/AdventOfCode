"""Preview or open one tracking issue per missing, officially released puzzle."""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
from html.parser import HTMLParser
import json
from pathlib import Path
import re
import subprocess
from urllib.request import Request, urlopen

ROOT = Path(__file__).resolve().parents[1]
PUBLIC_CALENDAR = 'https://adventofcode.com'
CONTACT = 'Christmas Code Express release watcher (hi.kyro@tuta.io)'
REPO_RE = r'[a-zA-Z0-9_.-]+/[a-zA-Z0-9_.-]+'
MAX_CALENDAR_BYTES = 512 * 1024


class Calendar(HTMLParser):
    def __init__(self, year: int):
        super().__init__()
        self.year = year
        self.days = set()

    def handle_starttag(self, tag, attrs):
        if tag != 'a':
            return
        href = dict(attrs).get('href') or ''
        match = re.fullmatch(
            rf'(?:https://adventofcode\.com)?/{self.year}/day/([1-9]|1[0-9]|2[0-5])/?',
            href,
        )
        if match:
            self.days.add(int(match[1]))


def parse_calendar(html: str, year: int) -> set[int]:
    if not re.search(rf'<title>\s*Advent of Code {year}\s*</title>', html, flags=re.I):
        raise ValueError(f'Expected the official Advent of Code {year} calendar')
    parser = Calendar(year)
    parser.feed(html)
    parser.close()
    if parser.days and parser.days != set(range(1, max(parser.days) + 1)):
        raise ValueError('Non-contiguous calendar; inspect the official layout before proceeding')
    return parser.days


def fetch_days(year: int) -> set[int]:
    url = f'{PUBLIC_CALENDAR}/{year}'
    headers = {'User-Agent': CONTACT, 'Accept': 'text/html'}
    with urlopen(Request(url, headers=headers), timeout=25) as response:
        if response.geturl().rstrip('/') != url:
            raise ValueError(f'Calendar redirected unexpectedly for {year}')
        page = response.read(MAX_CALENDAR_BYTES + 1)
    if len(page) > MAX_CALENDAR_BYTES:
        raise ValueError('Unexpectedly large calendar response')
    return parse_calendar(page.decode('utf-8'), year)


def gh(*args, stdin=None):
    return subprocess.run(['gh', *args], check=True, capture_output=True,
                          input=stdin, text=True, timeout=45).stdout


def gh_issues(repo: str) -> list[dict]:
    output = gh('api', '--paginate', f'repos/{repo}/issues?state=all&per_page=100').strip()
    decoder = json.JSONDecoder()
    issues = []
    # gh api writes a stream of one JSON array per page.
    while output:
        page, end = decoder.raw_decode(output)
        if not isinstance(page, list):
            raise ValueError('Expected pages of repository issues')
        issues.extend(issue for issue in page if 'pull_request' not in issue)
        output = output[end:].lstrip()
    return issues


def marker(year: int, day: int) -> str:
    return f'<!-- cce-released:{year}-{day:02d} -->'


def issue_title(year: int, day: int) -> str:
    return f'[Puzzle] {year} Day {day:02d}'


def already_tracked(issues: list[dict], year: int, day: int) -> bool:
    title = re.compile(rf'\[Puzzle\] {year} Day 0?{day}', re.I)
    return any(marker(year, day) in (issue.get('body') or '')
               or title.fullmatch((issue.get('title') or '').strip())
               for issue in issues)


def archived_days(inventory: dict, year: int) -> int:
    count = inventory['years'].get(str(year), 0)
    if type(count) is not int or not 0 <= count <= 25:
        raise ValueError(f'Invalid archived day count for {year}')
    return count


def issue_body(year: int, day: int, repo: str) -> str:
    return f"""{marker(year, day)}
The [official Advent of Code puzzle]({PUBLIC_CALENDAR}/{year}/day/{day}) is released and is not yet in this archive.

- [ ] Implement each computational part in Python, JavaScript and C++.
- [ ] Add an original explanation, source attribution, and contributor credit.
- [ ] Add a meaningful public example and independently constructed edge fixtures.
- [ ] Open a pull request after the solutions are ready.

See [CONTRIBUTING.md](https://github.com/{repo}/blob/HEAD/CONTRIBUTING.md) in this repository. Do not post personal puzzle inputs, cookies, tokens, or full official puzzle text.
"""


def main():
    today = datetime.now(timezone.utc)
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo', help='GitHub OWNER/REPO (required with --apply)')
    p.add_argument('--year', default=today.year, type=int, help='calendar year')
    p.add_argument('--apply', action='store_true', help='create issues instead of previewing')
    args = p.parse_args()
    if not 2015 <= args.year <= today.year:
        p.error('enter an Advent of Code year from 2015 through the current year')
    if args.repo and not re.fullmatch(REPO_RE, args.repo):
        p.error('--repo must be OWNER/REPO')
    if args.apply and not args.repo:
        p.error('--apply requires --repo')
    try:
        inventory = json.loads((ROOT / 'data/released-inventory.json').read_text(encoding='utf-8'))
        count = archived_days(inventory, args.year)
        missing = sorted(day for day in fetch_days(args.year) if day > count)
        if not missing:
            print(f'No calendar days are missing for {args.year}.')
            return
        # Query all states: deliberately closed issues are not reopened or duplicated.
        existing = gh_issues(args.repo) if args.apply else []
        for day in missing:
            title = issue_title(args.year, day)
            if already_tracked(existing, args.year, day):
                print(f'Already tracked: {title}')
                continue
            if not args.apply:
                print(f'Preview: {title}')
                continue
            data = json.dumps({'title': title, 'body': issue_body(args.year, day, args.repo)})
            response = json.loads(gh('api', '--method', 'POST',
                                     f'repos/{args.repo}/issues', '--input', '-', stdin=data))
            print(f"Created: {response['html_url']}")
    except subprocess.CalledProcessError as error:
        p.exit(1, f'GitHub CLI failed: {error.stderr.strip()}\n')
    except (KeyError, OSError, subprocess.TimeoutExpired, ValueError) as error:
        p.exit(1, f'Could not check the calendar: {error}\n')


if __name__ == '__main__':
    main()
