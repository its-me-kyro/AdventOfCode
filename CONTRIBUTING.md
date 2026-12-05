# Contributing to Christmas Code Express

You don't need to solve an entire year, know all three required languages,
or be an experienced Git user. A reproducible bug report, one language
implementation, or a clearer explanation is a useful contribution. Tell us
which piece you're tackling so other contributors don't duplicate it.

## 1. Pick something to work on

- Look in **Issues** for a puzzle or bug. For a new report, choose the matching
  issue template. Include the year, day, part, language, and a small input
  that you can share, with the expected and actual answer.
- A release tracking issue lists the full day. You can volunteer for a single
  language there. Coordinate a shared branch or submit your work as a draft;
  the full release check won't pass until the new day's required languages
  and metadata are all present.
- Never attach your personalized puzzle input, AoC cookies, private answers,
  or login tokens. Link to the [official puzzle](https://adventofcode.com/)
  rather than copying its story or instructions.

## 2. Set up a local copy

Install [Git](https://git-scm.com/downloads), [VS Code](https://code.visualstudio.com/),
[Node.js](https://nodejs.org/en/download) (24+), [Python](https://www.python.org/downloads/)
(3.10+), and the runtime or compiler for the language you're changing. The
website's **How to run** tab explains Python, Node.js, C++17, VS Code, Acode,
Termux, and how `input.txt` works. Full archive tests also need a Java
JDK and Rust; you only need the relevant compiler for your selected source.

Click **Fork** on GitHub. Copy your fork's HTTPS URL from its **Code** button
and use it in the first command below:

```sh
git clone https://github.com/YOUR-USERNAME/christmas-code-express.git
cd christmas-code-express
git switch -c solve-2026-day-5
```

If your fork has a different name, use that name in the URL and `cd` command.
Open the project folder in VS Code, then choose **Terminal → New Terminal**.

## 3. Edit source, tests, and credit

| What you're changing | Where to edit |
| --- | --- |
| New source implementation | `data/new-code/YEAR-DAY-PART.extension` |
| Existing implementation | Find the authoritative file using the generated source's **Provenance** header and [maintenance guide](MAINTENANCE.md); do not edit `solutions/` by hand. |
| Puzzle title, task, short approach | `data/guide.txt` |
| Original story summary, detailed approach, test explanation | `data/details.json` |
| Shareable test inputs and expected outputs | `data/test-cases/` |
| New release coverage | `data/released-inventory.json` |
| Your source credit | `data/credits.json`; see [CONTRIBUTORS.md](CONTRIBUTORS.md). |
| Extra license/attribution | Source notice and `data/provenance.json` as appropriate. |

Code reads a local `input.txt` and prints the answer. Don't hard-code a test
answer. Add at least one small fixture you can independently verify and,
when practical, an edge case that would catch a wrong implementation.
For filenames, use **no leading zero**, e.g. `2026-5-1.py`.

## 4. Test what you changed

```sh
node scripts/build.mjs
python scripts/test-solutions.py --year 2026 --day 5 --language python --require-all
node scripts/build.mjs
node scripts/check.mjs
```

Change the year, day and language to match your work. Existing tests for that
exact source hash should pass. The build updates the generated catalog and
`solutions/`; keep generated output alongside the editable files in the PR
when those files change. See the [maintenance guide](MAINTENANCE.md) for the
full verification gate and package release checklist.

Open `index.html`, visit the puzzle, switch languages, check the example
results, and look for your credit in **Credits** and the source viewer. To
test from a local web server, run `python -m http.server 8000` and open
[localhost:8000](http://localhost:8000). On some systems use `python3` or `py`.

## 5. Open a pull request

1. Run `git status` and inspect every changed file. Stage **only** your intended
   changes with `git add PATH`. Check that you didn't add private inputs.
2. Run `git commit -m "Add Python solution for 2026 Day 5 Part 1"` (adjust the
   message), then `git push -u origin HEAD`.
3. On your fork's GitHub page click **Compare & pull request**. Choose the
   original repository as the base and your branch as the comparison.
4. In the template, describe what changed, list verified tests and languages,
   and link the issue. Use `Closes #123` only when your PR finishes all work
   in that issue; use `Refs #123` for partial work.
5. Mark a work in progress as **Draft**. When the checks pass and the change
   is ready, request review. A maintainer merges approved changes.

If you're on Android, you can still report issues through GitHub or edit
small docs in a fork from your browser. Termux can be used for Git, Node.js,
Python and C++ if you're comfortable with the terminal. You don't need to
install all languages to make your first contribution.

## Help

For bugs, ideas, corrections, or legal questions, contact
[hi.kyro@tuta.io](mailto:hi.kyro@tuta.io).
