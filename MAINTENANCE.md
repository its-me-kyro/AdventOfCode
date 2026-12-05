# Maintaining the Code Express

## File map

| File/folder | What to edit |
|---|---|
| `data/guide.txt` | All puzzle titles, plain-language problems and solution approaches. Main editable list. |
| `data/details.json` | Optional narrative summaries, example answers or your explicitly labeled tested results. |
| `data/credits.json` | Public GitHub handles for new contributions, by source filename. See [CONTRIBUTORS.md](CONTRIBUTORS.md). |
| `data/new-code/` | Your newly written source code (create folder if absent). |
| `data/fixes/` | Corrected versions of the archived 2026 source files. |
| `version.json` | Release version and last-updated date. |
| `assets/styles.css` | Colors, layout, train and station styling. |
| `assets/app.js` | Navigation, searches, UI and download controls. |
| `scripts/build.mjs` | Generates all catalog and year-folder files. |
| `data/catalog.js`, `data/coverage.json`, `solutions/` | Generated files; do not edit these directly. |
| `source-original/` | Original reference sources. Leave these untouched. |

## Add tomorrow's puzzle

1. Open `data/guide.txt`. Find the `2026` heading at the end. Append exactly one line for Day 5 after Day 4. Use five fields separated by `|` (no vertical bars inside a field):

```
Puzzle title|Part 1 problem in simple words|Part 1 solution method|Part 2 problem in simple words|Part 2 solution method
```

   Replace the example fields with actual information once the puzzle is released. Day numbers are assigned from the order of lines under each year. Do not skip a day or insert a placeholder for an unreleased day. If Part 2 is not available, explicitly state that it is not yet available; update it after release.
2. Add an entry to `data/details.json` using key `2026-5`. Keep the JSON commas valid. Write your own brief story summary and any genuinely checked examples. Example shape (replace the sample text):

```json
"2026-5": {
  "story": "Your original narrative summary here.",
  "examples": {"1": "Sample input → verified answer", "2": "Sample input → verified answer"}
}
```

3. For three-language coverage, add six source files: `data/new-code/2026-5-1.py`, `2026-5-1.js`, `2026-5-1.cpp`, and the corresponding three `2026-5-2.*` files. Extra languages `.ts`, `.rs`, `.java` are optional. Format is YEAR-DAY-PART.extension. Use one file per language per part; don't duplicate an existing language for an archived part. Code should read `input.txt` beside it and print the result. Never publish your private input.
4. Add a credit for each new implementation in `data/credits.json`. Update the independent release count in `data/released-inventory.json`. Bump `version.json` to the next release (e.g. `26.6` for Day 5), update the release date and latest puzzle fields, and add a changelog entry. Do not change the release fields until the puzzle has actually been included.
5. Add fixture rows for each applicable part in `data/test-cases/`. Install Node.js and the toolchains if needed. In a terminal inside the project folder run:

```sh
node scripts/build.mjs
python scripts/test-solutions.py --require-all --timeout 240
node scripts/build.mjs
node scripts/check.mjs --complete
```

6. Open `index.html`, check the new day, test a sample locally, and download its year ZIP to confirm the updated files are inside. Publish the newly generated files together. Do not just upload the raw guide file.

## Add 2027 or any later year

Append a line containing only `2027` to `data/guide.txt`, then the Day 1 entry underneath. Add details and code as above with year `2027`. Change the version to `27.1` and date/releaseYear/releaseDay to the actual release. The year navigation, counts, search and ZIP selection automatically follow the generated catalog. No HTML changes are required. Add only officially released days; the number of days can vary by year.

## Version convention

`YY.sequence`: 26.4, 26.5, 26.6, …; first release of 2027 = 27.1. The suffix is the release sequence (it can match December day if you release daily). If a second fix is published on one day, increment the sequence or use `26.4.1`; update the date separately. Keep `releaseDay` for the latest included puzzle day and `updated` for the actual release date. After the checks finish, update the README snapshot table and release badges to match the actual results.

## Updating or correcting older problems

Find the year and day in `data/guide.txt`, edit the relevant problem or solution, update the details JSON, and rebuild. If a day is a noncomputational finale, use `No second computational task.` in its Part 2 algorithm field. If removing or renaming files, remove stale generated files in `solutions/` before rebuilding (back up any manually edited files first). For exact original puzzle text, use the official link rather than redistributing it.

## Source verification and user help

The source-code viewer shows test results per language. After editing or adding a solution, add a reproducible sample or independently calculated custom case in `scripts/test-solutions.py`, then run:

```sh
node scripts/build.mjs
python scripts/test-solutions.py
node scripts/build.mjs
node scripts/check.mjs
```

The second build embeds the test status from `data/code-tests.json`. A SHA-256 hash ties the status to the exact generated file; changed code cannot inherit stale results. Install language runtimes/compilers as needed. A failed or unavailable test must never be described as a verified solution. Add or edit the beginner How to use tutorial in `assets/app.js` (`SETUP` language data and `runGuide` renderer) and contact links in `index.html` and `assets/app.js`. The public help route is `#/run`.

## Full-coverage release gate
Run `node scripts/check.mjs --complete` after rebuilding with test results. The command deliberately fails if any computational part is missing Python, JavaScript or C++, or any of those implementations has not passed its sample tests. Use the website Code audit page to locate gaps. Run `node scripts/test-credits.mjs` after changing the credits schema. Do not delete missing entries to make the gate pass.

### Year-wise fixtures and release gates

New cases go in JSON shards under `data/test-cases/`. Each shard is an array of
objects with `year`, `day`, `part`, `input` (literal fixture input), `expected`
(the exact expected answer as a string), and optional `args` (an array of
strings) and `label`. Use public examples only when their reuse is appropriate,
or independently constructed inputs and independently calculated answers.
Never put personalized puzzle inputs, authentication data, or official puzzle
prose in a public ZIP.

After building, run a scoped iteration without disturbing other years:

```sh
python3 scripts/test-solutions.py --year 2015 --day 5 --require-all
node scripts/build.mjs
node scripts/check.mjs
```

The test ledger includes expected/actual results, input and source hashes,
fixture identity, and run time. `--require-all` makes unavailable compilers or
missing fixtures for selected files fail the invocation; it never means absent
sources exist. `node scripts/check.mjs --complete` separately enforces the
presence and evidence requirements before release. It checks both the three
required languages and any additional implementations shipped, independent
story summaries, explicit examples, and detailed explanations. Add detailed
explanations alongside examples in `data/details.json` under
`"explanations": {"1": "...", "2": "..."}`. A version change alters generated
source headers; rebuild, rerun all implementations, then rebuild again before
using the strict gate.

For real browser testing, serve the directory over a loopback URL and set
`CCE_TEST_URL` to the local address; set `CHROMIUM_PATH` if Chromium is not at
the platform default. Without a URL, the smoke test injects assets into a
blank page and does not claim real URL or clipboard results. The browser suite
applies the year list from the active catalog and checks exact contents of
single-year, multiple-year, and all-year ZIPs.

For licensed source imports, preserve copyright and license notices with the
exact upstream URL and commit. If you adapt an implementation, mark changes.
Do not pull helper clients that download personalized inputs or submit
answers. Verify the wrapped entry point with the local fixture runner before
displaying it as tested.

### Add an additional language

1. Add a unique file extension, label, and command to the language registry in
   `scripts/build.mjs` and include the extension in its new-code filename
   matcher. Only add to the legacy parser if importing an actual legacy file.
2. Extend the filename and command registry in `scripts/test-solutions.py`.
   Detect an unavailable toolchain explicitly; compile/run as needed in a temporary
   directory. Keep the bare-answer convention, local `input.txt`, and shared
   independent fixtures; don't silently treat compilation as a runtime test.
3. Extend the developer handbook's language table in `assets/app.js` and the
   browser setup options test. Ensure sample code renders and downloads with the
   correct extension. Keep Python, JavaScript, and C++ as the required baseline
   unless the project owner changes that requirement.
4. Rebuild, run the new language with verified fixtures, and rebuild again. Check
   the source metadata, exact copy/download contents, and the containing ZIP.
   Include attribution in the source and download whenever the code is adapted.

### Create the final website ZIP

Assign the release label and separate update date in `version.json`. Run a
fresh full fixture pass on the rebuilt sources, then invoke:

```sh
python3 scripts/package-release.py --output-dir ../dist --chromium /path/to/chromium
```

The packager rejects incomplete work before writing an archive. It then runs
the real browser entry-point test, writes verification and checksum records
inside the archive, and checks every archived file against the tested work
tree. Keep the `--chromium` flag only if needed for your environment.

For any new licensed adaptation, an optional per-file `data/provenance.json`
entry (keyed by the exact `YEAR-DAY-PART.extension`) supplies `mode`
(`adapted` or `third-party data`), `author`, `license`, upstream HTTPS
`url`, pinned `revision` hash, and a verbatim `notice` marker found inside
the complete source notice. The build refuses malformed entries and exposes
valid provenance next to the code. This check does not replace verifying the
upstream license or carrying its full required boilerplate into the source
download.

When adding an officially released day or year, update
`data/released-inventory.json` from the organizer's calendar at the same time.
Keep `verifiedAsOf` current and add a ceremonial exclusion only when there is
no computational part. The structural and release checks compare the catalog
with this independently set inventory, so an accidentally omitted year
cannot look complete.

### GitHub workflow

See [GITHUB_SETUP.md](GITHUB_SETUP.md) for opt-in release issues and the PR flow. When 
a puzzle arrives, use the tracking issue to coordinate actual solutions, register 
credit, and link the tested PR. Detection does not change the released inventory.
