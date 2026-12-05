import { createFileRoute } from "@tanstack/react-router";
import { Shell } from "@/components/shell";
import { AUTHOR_URL } from "@/lib/aoc/catalog";

export const Route = createFileRoute("/privacy")({ component: Privacy });

function Privacy() {
  return (
    <Shell>
      <article className="mx-auto max-w-2xl px-4 py-12">
        <h1 className="text-4xl font-semibold tracking-tight">Privacy</h1>
        <p className="mt-2 text-sm text-muted">Updated December 2026</p>
        <p className="mt-4 text-muted">
          This site stores one thing in your browser: the light or dark theme choice, under the key aoc-theme
          in localStorage. That value never leaves the browser.
        </p>
        <h2 className="mt-8 text-xl font-semibold">Fonts</h2>
        <p className="mt-2 text-muted">
          IBM Plex is loaded from Google Fonts. Requesting those files can send your IP address and browser
          details to Google. Their privacy policy covers that request.
        </p>
        <h2 className="mt-8 text-xl font-semibold">What is not collected</h2>
        <p className="mt-2 text-muted">
          There is no account, no analytics script, and no puzzle-input upload. Your personal Advent of Code
          input should stay in a local input.txt file and should not be committed.
        </p>
        <h2 className="mt-8 text-xl font-semibold">Contact</h2>
        <p className="mt-2 text-muted">
          Questions:{" "}
          <a className="text-fg underline-offset-2 hover:underline" href={AUTHOR_URL} target="_blank" rel="noreferrer">
            github.com/its-me-kyro
          </a>
          .
        </p>
      </article>
    </Shell>
  );
}
