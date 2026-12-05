# Contributors and puzzle credits

**Project maintainer:** Kyro · [hi.kyro@tuta.io](mailto:hi.kyro@tuta.io)

**Founding archive:** the site marks the implementations inherited from v26.5
as **Christmas Code Express Core**. That is a group credit for the initial
archive, not a claim about an individual or the author of any third-party
source. Original copyright and license notices remain in the source and in
the [provenance file](data/provenance.json). [Eric Wastl](https://adventofcode.com/about)
created Advent of Code.

To see who contributed which puzzle solutions, open the website and choose
**Credits**. The site reads its contributor data from
[`data/credits.json`](data/credits.json); this page is a guide, not a second
list that needs manual synchronization.

## Add your own credit

1. Open `data/credits.json` and find or add the exact source key:
   `YEAR-DAY-PART.extension`. Use no leading zero for the day.
2. Add your **public GitHub username** without the `@`. Use a separate key
   for each file you actually wrote or materially improved. Keep existing
   credits; append a username for genuine coauthors. Ask before listing
   someone else.
3. Rebuild and check the site using the [contribution guide](CONTRIBUTING.md).
   Include the metadata in the same PR as your source or credit correction.

For example, if you and a collaborator wrote the Python solution for
2026 Day 5 Part 1, the corresponding JSON entry would be:

```json
{
  "2026-5-1.py": ["your-github-handle", "coauthor-handle"]
}
```

This is an example key, not a contribution to the repository. Use your real
handle and a key matching a source file in your PR. Add a comma between
entries, not after the last one. For a documentation-only contribution, give
yourself credit in the PR description; don't add your name to a solution file.
For licensed code, keep the upstream author and license in the source and
provenance metadata. A contributor credit does not replace that notice.
