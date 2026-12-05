# Advent of Code Solutions Website

A modern, dark-themed (with light mode) website that presents Advent of Code solutions organised by **year → day → part → language**.

**Repository:** [github.com/its-me-kyro/AdventOfCode](https://github.com/its-me-kyro/AdventOfCode)  
**Author:** [Kyro](https://github.com/its-me-kyro) (`@its-me-kyro`)

---

## Features

- Clean solution explorer with search and filters (year, language, part)
- Syntax-highlighted code viewer with one-click copy
- Clear instructions for providing your own puzzle input
- Dark / light theme switcher (preference remembered)
- Responsive layout for desktop, tablet and mobile
- Lightweight static site — no framework required
- Designed for easy expansion when new years or languages are added

## Current content

| Year | Language   | Days completed | Solutions |
|------|------------|----------------|-----------|
| 2026 | JavaScript | 1–4            | 8         |

## Project structure

```text
AdventOfCode-Website/
├── index.html              # Main page
├── css/styles.css          # Theme + layout
├── js/
│   ├── solutions-data.js   # Solutions index (add new entries here)
│   └── app.js              # App logic (filters, modal, theme, copy)
├── solutions/
│   └── 2026/               # Source files mirrored from the main repo
├── pages/
│   ├── about.html
│   ├── license.html
│   └── privacy.html
├── LICENSE                 # MIT
└── README.md
```

## Adding a new solution

1. Place the source file in the appropriate folder under `solutions/`  
   (e.g. `solutions/2026/day5-part1.js`).
2. Add an entry to the `SOLUTIONS` array in `js/solutions-data.js`.
3. That’s it — the explorer will pick it up automatically.

Do **not** commit personal puzzle inputs (`input.txt`).

## Running locally

Any static file server works. Examples:

```bash
# Python
python -m http.server 8080

# Node
npx serve .

# VS Code Live Server, etc.
```

Then open `http://localhost:8080`.

## License

MIT License — see [LICENSE](LICENSE).

Copyright © 2026 Kyro.
