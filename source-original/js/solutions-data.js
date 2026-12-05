/**
 * Solutions index for the Advent of Code Solutions website.
 *
 * Structure mirrors the repository layout so that adding a new
 * solution file and updating this index (or regenerating it)
 * is enough for the site to display it.
 *
 * Do NOT store personal puzzle inputs here.
 */

const SOLUTIONS = [
  // ─── 2026 ───────────────────────────────────────────────
  {
    id: "2026-01-1-js",
    year: 2026,
    day: 1,
    part: 1,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 1 – Part 1",
    file: "solutions/2026/day1-part1.js",
    githubPath: "2026/day1-part1.js",
    aocUrl: "https://adventofcode.com/2026/day/1",
    inputConvention: "js"
  },
  {
    id: "2026-01-2-js",
    year: 2026,
    day: 1,
    part: 2,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 1 – Part 2",
    file: "solutions/2026/day1-part2.js",
    githubPath: "2026/day1-part2.js",
    aocUrl: "https://adventofcode.com/2026/day/1",
    inputConvention: "js"
  },
  {
    id: "2026-02-1-js",
    year: 2026,
    day: 2,
    part: 1,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 2 – Part 1",
    file: "solutions/2026/day2-part1.js",
    githubPath: "2026/day2-part1.js",
    aocUrl: "https://adventofcode.com/2026/day/2",
    inputConvention: "js"
  },
  {
    id: "2026-02-2-js",
    year: 2026,
    day: 2,
    part: 2,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 2 – Part 2",
    file: "solutions/2026/day2-part2.js",
    githubPath: "2026/day2-part2.js",
    aocUrl: "https://adventofcode.com/2026/day/2",
    inputConvention: "js"
  },
  {
    id: "2026-03-1-js",
    year: 2026,
    day: 3,
    part: 1,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 3 – Part 1",
    file: "solutions/2026/day3-part1.js",
    githubPath: "2026/day3-part1.js",
    aocUrl: "https://adventofcode.com/2026/day/3",
    inputConvention: "js"
  },
  {
    id: "2026-03-2-js",
    year: 2026,
    day: 3,
    part: 2,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 3 – Part 2",
    file: "solutions/2026/day3-part2.js",
    githubPath: "2026/day3-part2.js",
    aocUrl: "https://adventofcode.com/2026/day/3",
    inputConvention: "js"
  },
  {
    id: "2026-04-1-js",
    year: 2026,
    day: 4,
    part: 1,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 4 – Part 1",
    file: "solutions/2026/day4-part1.js",
    githubPath: "2026/day4-part1.js",
    aocUrl: "https://adventofcode.com/2026/day/4",
    inputConvention: "js"
  },
  {
    id: "2026-04-2-js",
    year: 2026,
    day: 4,
    part: 2,
    language: "javascript",
    languageLabel: "JavaScript",
    languageIcon: "mdi:language-javascript",
    title: "Day 4 – Part 2",
    file: "solutions/2026/day4-part2.js",
    githubPath: "2026/day4-part2.js",
    aocUrl: "https://adventofcode.com/2026/day/4",
    inputConvention: "js"
  }
];

/** Language → input instructions */
const INPUT_HELP = {
  js: {
    title: "JavaScript (Node.js)",
    steps: [
      "Place your personal puzzle input in a file named <code>input.txt</code> in the same directory as the solution script (or in the repository root if that is how the script is written).",
      "Open a terminal in that directory.",
      "Run the solution with: <code>node &lt;filename&gt;.js</code>"
    ],
    note: "Never commit your personal <code>input.txt</code> — it is unique to your Advent of Code account."
  },
  python: {
    title: "Python",
    steps: [
      "Place your personal puzzle input in a file named <code>input.txt</code> next to the solution script.",
      "Run: <code>python part1.py</code> (or the corresponding filename)."
    ],
    note: "Do not include private puzzle inputs in the repository."
  },
  rust: {
    title: "Rust",
    steps: [
      "Place your personal puzzle input in a file named <code>input.txt</code> next to the binary, <strong>or</strong> pipe it via stdin.",
      "Compile and run: <code>rustc part1.rs && ./part1</code>",
      "Or with Cargo: <code>cargo run</code>"
    ],
    note: "Prefer reading from <code>input.txt</code>; fall back to stdin is supported in many solutions."
  },
  default: {
    title: "Running the solution",
    steps: [
      "Place your personal Advent of Code puzzle input in a file named <code>input.txt</code> according to the conventions used by the language.",
      "Follow the language-specific instructions in the source file comments."
    ],
    note: "Never publish or commit your private puzzle inputs."
  }
};

/** Repo base URL */
const REPO = {
  owner: "its-me-kyro",
  name: "AdventOfCode",
  url: "https://github.com/its-me-kyro/AdventOfCode",
  rawBase: "https://raw.githubusercontent.com/its-me-kyro/AdventOfCode/main/"
};
