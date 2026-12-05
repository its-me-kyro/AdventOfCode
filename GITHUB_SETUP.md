# Set up Christmas Code Express on GitHub

## First upload

1. Create an empty repository. The ZIP already contains a README, MIT
   license and ignore rules, so don't initialize these on GitHub.
2. Extract the ZIP. Commit its contents at the repository root,
   including hidden files such as `.github/`, `.gitignore`, and `.nojekyll`.
   The web upload can make it easy to miss dotfiles; use Git from the
   extracted folder if you're not sure.
3. Ensure **Issues** and **Actions** are enabled. Check the **Actions**
   tab for the **Verify** workflow. Before protecting the default branch,
   let the check run once; then require its successful result and review
   before merge. Leave workflow access and permissions as narrow as possible.
4. For a live website, go to **Settings → Pages → Deploy from a branch**,
   select your default branch and `/(root)`. See the
   [official Pages setup guide](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site).
   If releasing a ZIP too, attach it separately under **Releases**.

If the repository is empty, these optional commands push the extracted
files. Replace the URL with your actual GitHub repository URL:

```sh
git init -b main
git status --short
git add --all
git commit -m "Import Christmas Code Express v26.5.1"
git remote add origin https://github.com/OWNER/REPO.git
git push -u origin main
```

## Preview, then enable puzzle tracking

On the default branch, go to **Actions → Watch for new puzzles → Run workflow**.
Leave **Create issues** off for the first run to preview the result without
writing to GitHub. Switch it on to create missing tracking issues for that run.
An optional year lets you explicitly check a year rather than the current
Advent of Code season. The workflow compares the public official calendar
with the included inventory. A real issue-creation run checks all existing issue states so reruns do not reopen or duplicate tracking issues. It does not use a
session cookie, fetch private inputs, or make submissions to Advent of Code.

For scheduled checks, go to **Settings → Secrets and variables → Actions →
Variables**, then add repository variable `AOC_WATCH_ENABLED` with the value
`true`. Issues must stay enabled. A run may be delayed by GitHub, so the
schedule is not an exact notification time. Scheduled workflows run from the
default branch. Disable by removing the variable or disabling the workflow.

## From issue to tested PR

1. Claim an item on the new puzzle's tracking issue. Write real solutions and
   original explanations, add shareable test cases and credit, and
   rebuild the site as explained in [CONTRIBUTING.md](CONTRIBUTING.md).
2. Push a solution branch. Use the normal GitHub PR form, or use the optional
   tool below to preview and open a draft for the already-pushed branch.
3. The PR must pass verification and a maintainer must review it. Don't close
   the full-day tracking issue until all required implementations, examples,
   explanations, and coverage are in place. The workflow does not produce
   puzzle code or mark unchecked answers as correct.

With [GitHub CLI](https://cli.github.com/) installed and authenticated
(`gh auth login`), substitute your repository, branch, and tracking issue:

```sh
python scripts/github-open-pr.py --repo OWNER/REPO --head OWNER:BRANCH --year 2026 --day 5 --issue 123
```

The default is a preview. Add `--apply` only when you're ready to open
the draft on GitHub. Don't paste or commit your token.

### Optional: open a draft automatically after verification

This is separate from puzzle detection. In **Settings → Secrets and variables
→ Actions → Variables**, set repository variable `AOC_AUTO_PR_ENABLED` to
`true`. Under **Settings → Actions → General → Workflow permissions**, enable
**Allow GitHub Actions to create and approve pull requests**. This project uses
that permission only to create a draft, not to approve or merge.

A maintainer pushes a complete, tested solution branch in the same repository
with the name `solutions/YYYY-day-DD`, e.g. `solutions/2026-day-05`. The
**Open verified puzzle draft** workflow waits for the **Verify** workflow to
succeed. It opens a draft only for a new puzzle not in the default branch and
only if the branch still points to the verified commit and used the same Verify workflow as the default branch. It never executes
solution branch code in the job that has write permission. A bot-created PR
may show **Approve workflows to run** on GitHub; a maintainer handles that
and the final review. For forked or partial work, open a normal PR instead.

## Turn on a live GitHub Actions badge

The README includes bundled-release badges and a link to the workflow files.
Once the repository exists and the workflow has run, use the workflow page's
**Create status badge** option to copy the real badge URL. Paste it in the
README under **GitHub workflows**. GitHub also documents the
[workflow badge URL format](https://docs.github.com/en/actions/how-tos/monitor-workflows/add-a-status-badge).
No repository-specific badge, live checks, or deployed site is implied by
the archive alone.

## Before making the repository public

Keep personalized inputs, cookies, private answers, local drafts, and tokens
out of Git and ZIPs. Inspect staged changes before your first push. The project
is independently written study material; it links to the official puzzles
and preserves any third-party license notices. See [LICENSE](LICENSE) and
[CONTRIBUTORS.md](CONTRIBUTORS.md).
