<p align="center">
  <img src="./assets/readme-train.gif" width="960" alt="Christmas Code Express: a steam train rolling through a snowy night, with the archive coverage statistics" />
</p>

<h1 align="center">Christmas Code Express</h1>
<p align="center"><strong>Follow the rails from puzzle to working code.</strong></p>
<p align="center">
  A train-themed, offline-first Advent of Code study archive maintained by <strong>Kyro</strong>.
</p>
<p align="center">
  <a href="./version.json"><img alt="Version 26.9" src="https://img.shields.io/badge/release-v26.9-F0B35A?style=for-the-badge"></a>
  <a href="./VALIDATION.md"><img alt="529 of 529 computational parts covered" src="https://img.shields.io/badge/parts-529%2F529-21745D?style=for-the-badge"></a>
  <a href="./VALIDATION.md"><img alt="6,570 fixture runs passed for v26.9" src="https://img.shields.io/badge/fixture_runs-6%2C570_passed-21745D?style=for-the-badge"></a>
  <a href="./LICENSE"><img alt="Project license: MIT" src="https://img.shields.io/badge/project_license-MIT-7957C7?style=for-the-badge"></a>
</p>
<p align="center">
  <img alt="Python 3" src="https://img.shields.io/badge/Python-3-3776AB?style=flat-square&logo=python&logoColor=white">
  <img alt="JavaScript with Node.js" src="https://img.shields.io/badge/JavaScript-Node.js-339933?style=flat-square&logo=nodedotjs&logoColor=white">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white">
  <a href="mailto:hi.kyro@tuta.io"><img alt="Contact Kyro by email" src="https://img.shields.io/badge/contact-Kyro-B54853?style=flat-square"></a>
</p>
<p align="center">
  <a href="#quick-start">Quick start</a> ·
  <a href="#whats-in-the-archive">What’s inside</a> ·
  <a href="#repository-structure">Structure</a> ·
  <a href="#verification">Verification</a> ·
  <a href="#contributors">Contributors</a> ·
  <a href="#github-workflows">GitHub workflows</a> ·
  <a href="#license-and-credits">License</a>
</p>

## What's in the archive

| v26.9 · puzzle snapshot through December 8, 2026 | Coverage |
| :--- | :--- |
| Puzzle days | **270**, from 2015 through [2026 Day 8](https://adventofcode.com/2026/day/8) |
| Computational parts | **529**, each with Python, JavaScript, and C++ |
| Preserved extra implementations | **30** across Java, Rust, and TypeScript |
| Runtime verification | **1,617** source files, **6,570** passing example and edge-case runs |

- **Explore the archive:** Browse the railway timeline, search by topic, or switch between light and dark themes.
- **Learn the approach:** Each puzzle links to its original story and includes an independent summary, plain-language problem explanation, and tested examples.
- **Read, copy, or download code:** Switch languages on the puzzle page and see the source and recorded results side by side.
- **Take whole years offline:** Download one year, a selection of years, or the complete year archive.
- **See who contributed:** Open the **Credits** tab to browse authors by puzzle, part, and language.
- **Start as a beginner:** The **How to run** handbook covers VS Code, Node.js, Python, C++ compilers, Acode, Termux, and input files.

The 11 ceremonial final-star steps are listed in the archive but do not require a program.

## Quick start

1. Extract the release ZIP or clone this repository.
2. Open `index.html`. You do not need to install anything to browse the archive.
3. Pick a puzzle and use its language selector, or open **How to run** for installation and first-run instructions.

If local-file clipboard access is restricted, run the following from the project root and open [localhost:8000](http://localhost:8000):

```sh
python -m http.server 8000
```

### Run a solution

1. In VS Code's **Explorer**, expand `solutions/`, the year, the day, and the part you want to run. For example: `solutions/2026/day-05/part-1/`.
2. Open the language folder, such as `javascript/`. Save your personal puzzle input as `input.txt` in that folder, next to `solution.js`. Keep the input out of the source file and do not commit it.
3. Right-click the **language folder** in Explorer (not the solution file or the parent `part-1` folder), then choose **Open in Integrated Terminal**. This opens a terminal in the folder that contains the solution and `input.txt`.
4. If you chose JavaScript, type `node solution.js` in that terminal and press **Enter**. For another language, use the matching command below:

| Language | Command |
| :--- | :--- |
| Python | `python solution.py` |
| JavaScript | `node solution.js` |
| C++17 | `g++ -std=c++17 -O2 solution.cpp -o solution`, then `./solution` |
 
On Windows, use `py` if that is your Python launcher. For C++, name the output `solution.exe` and run `.\solution.exe`. The examples in this archive are not your personalized answers.

## Repository structure

```text
.
├── .github/                   # Actions, issue forms, and pull request template
├── index.html                # Static website entry point
├── assets/
│   ├── app.js                # Navigation, source viewer, and tutorial
│   ├── styles.css            # Train-themed interface
│   ├── zip.js                # Browser-generated year downloads
│   └── readme-train.gif      # Animated banner for this README
├── data/
│   ├── guide.txt             # Puzzle descriptions and short approaches
│   ├── credits.json          # Public GitHub handles by implementation
│   ├── details.json          # Stories, detailed explanations, and examples
│   ├── new-code/             # Editable source added to the archive
│   ├── test-cases/           # Reproducible input and expected-output fixtures
│   ├── code-tests.json       # Source hashes and actual fixture results
│   ├── provenance.json       # Attribution for licensed source or data
│   └── released-inventory.json
├── solutions/                # Generated year, day, and part folders
├── scripts/                  # Builder, coverage checks, tests, and packager
├── source-original/          # Earlier project source kept for reference
├── LICENSE
├── CHANGELOG.md
├── CONTRIBUTING.md
├── CONTRIBUTORS.md
├── GITHUB_SETUP.md
├── MAINTENANCE.md
├── VALIDATION.md
└── version.json
```

## Verification

The badges reflect the **v26.9 release**, not a live CI workflow. Every shipped implementation passed its recorded fixtures, and the site was checked in Chromium for code copying, source downloads, all puzzle pages, mobile layout, and single-year, selected-year, and all-year ZIPs. See [VALIDATION.md](./VALIDATION.md) for the results.

To rebuild and check a changed version, install Node.js 24, Python 3, and a C++17 compiler. For a strict run covering the preserved extra languages, also install Java and Rust:

```sh
node scripts/build.mjs
python scripts/test-solutions.py --require-all --timeout 240
node scripts/build.mjs
node scripts/check.mjs --complete
```

See [MAINTENANCE.md](./MAINTENANCE.md) for year-by-year tests, adding puzzles and languages, and building a verified release ZIP.

## Publish on GitHub Pages

Commit the **extracted project files**, not just the ZIP. Put `index.html`, `README.md`, and the other root files at the repository root. In **Settings → Pages**, choose **Deploy from a branch**, then select `main` and `/(root)` if that is where you put the site. See [GitHub’s Pages setup instructions](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site).

Upload this ZIP unchanged if you attach it to a GitHub Release. Its [checksums](./SHA256SUMS.txt) verify the files in the release package, not edits you make to a source branch later.

## GitHub workflows

[![Actions workflows](https://img.shields.io/badge/GitHub-Actions-2088FF?style=flat-square&logo=githubactions&logoColor=white)](./.github/workflows)
[![Repository setup](https://img.shields.io/badge/GitHub-setup-24292F?style=flat-square&logo=github)](./GITHUB_SETUP.md)

The repository includes issue forms, a pull request checklist, validation on pushes and PRs, and an opt-in workflow that opens one tracking issue per new official puzzle. An issue tracks the work; it doesn't generate a solution or mark one verified. Read [GitHub setup](./GITHUB_SETUP.md) to turn on the watcher and set up solution PRs and live workflow badges.

## Contributors

**Kyro** maintains the project. **Christmas Code Express Core** is the group credit for the founding archive. New contributions are credited by puzzle, part, and language. Both parts of [2026 Day 5](https://adventofcode.com/2026/day/5), [Day 6](https://adventofcode.com/2026/day/6), [Day 7](https://adventofcode.com/2026/day/7), and [Day 8](https://adventofcode.com/2026/day/8) credit [@its-me-kyro](https://github.com/its-me-kyro) in all three languages. Open **Credits** on the site to see the complete breakdown, or read [CONTRIBUTORS.md](./CONTRIBUTORS.md) to add your name in the same PR as your contribution.

New to GitHub? The [step-by-step contribution guide](./CONTRIBUTING.md) covers your first fork, code change, test, and pull request. Bug reports, clearer explanations, and tested fixes are welcome.

## License and credits

The project is available under the [MIT License](./LICENSE). Separately licensed source or data retains its own notices; see [the provenance manifest](./data/provenance.json) and the relevant source files.

[Advent of Code](https://adventofcode.com/about) was created by **Eric Wastl**. Christmas Code Express is an independent study archive, not affiliated with Advent of Code. Original puzzle stories are linked, not republished. Do not commit personalized puzzle inputs, login cookies, or session tokens.

## Contact

For issues, suggestions, corrections, or legal inquiries, email **[hi.kyro@tuta.io](mailto:hi.kyro@tuta.io)**. You can also use the repository’s Issues tab for reproducible bugs.
