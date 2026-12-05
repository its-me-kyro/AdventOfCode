"""Offline tests: no calendar or GitHub calls and no repository credentials."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import unittest
from unittest.mock import patch

HERE = Path(__file__).resolve().parent


def load(filename, name):
    spec = spec_from_file_location(name, HERE / filename)
    obj = module_from_spec(spec)
    spec.loader.exec_module(obj)
    return obj


watch = load('github-watch-puzzles.py', 'watch')
pull = load('github-open-pr.py', 'pull')


class GitHubHelpers(unittest.TestCase):
    def test_calendar_only_uses_released_links_for_requested_year(self):
        sample = """<title>Advent of Code 2026</title>
        <a href="/2026/day/1">one</a>
        <a href="https://adventofcode.com/2026/day/2">two</a>
        <span>3</span><a href="/2026/day/2">duplicate</a>
        <a href="/2025/day/20">wrong year</a><a href="/2026/day/31">not a puzzle</a>
        <a href="https://example.org/2026/day/3">wrong host</a>"""
        self.assertEqual(watch.parse_calendar(sample, 2026), {1, 2})

    def test_empty_calendar_and_error_pages(self):
        self.assertEqual(watch.parse_calendar('<title>Advent of Code 2026</title>', 2026), set())
        for data in ['<title>Login</title>', '<title>Advent of Code 2026</title><a href="/2026/day/2">']:
            with self.assertRaises(ValueError):
                watch.parse_calendar(data, 2026)

    def test_closed_issues_and_renamed_issues_are_not_duplicated(self):
        self.assertTrue(watch.already_tracked([{'title': '[puzzle] 2026 day 5', 'state': 'closed'}], 2026, 5))
        self.assertTrue(watch.already_tracked([{'title': 'Renamed', 'body': watch.marker(2026, 5)}], 2026, 5))
        self.assertFalse(watch.already_tracked([{'title': '[Puzzle] 2026 Day 05'}], 2026, 6))
        self.assertIn(watch.marker(2026, 5), watch.issue_body(2026, 5, "example/cce"))

    def test_github_lookup_uses_all_pages_and_excludes_prs(self):
        with patch.object(watch, 'gh', return_value='[{"number":1},{"pull_request":{}}][{"number":2}]') as gh:
            self.assertEqual(watch.gh_issues('example/cce'), [{'number': 1}, {'number': 2}])
            gh.assert_called_once_with('api', '--paginate', 'repos/example/cce/issues?state=all&per_page=100')

    def test_draft_references_issue_without_closing_it(self):
        title, body = pull.title_and_body(2026, 5, 42)
        self.assertEqual(title, 'Add 2026 Day 05 solutions')
        self.assertIn('Related: #42', body)
        self.assertIn('https://adventofcode.com/2026/day/5', body)
        self.assertNotIn('Closes #42', body)

    def test_archived_inventory_count(self):
        self.assertEqual(watch.archived_days({'years': {'2026': 4}}, 2026), 4)
        self.assertEqual(watch.archived_days({'years': {}}, 2026), 0)
        with self.assertRaises(ValueError):
            watch.archived_days({'years': {'2026': True}}, 2026)


if __name__ == '__main__':
    unittest.main()
