import { createFileRoute } from "@tanstack/react-router";
import { Shell } from "@/components/shell";
import { AUTHOR_URL, REPO_URL } from "@/lib/aoc/catalog";

export const Route = createFileRoute("/about")({ component: About });

function About() {
  return (
    <Shell>
      <article className="mx-auto max-w-2xl px-4 py-12">
        <h1 className="text-4xl font-semibold tracking-tight">About</h1>
        <p className="mt-4 text-muted">
          AoC Archive is a browser for Advent of Code solutions, organised as year, day, part, and language.
          It is made by{" "}
          <a className="text-fg underline-offset-2 hover:underline" href={AUTHOR_URL} target="_blank" rel="noreferrer">
            Kyro
          </a>
          .
        </p>
        <h2 className="mt-8 text-xl font-semibold">Star the repository</h2>
        <p className="mt-2 text-muted">
          The project lives at{" "}
          <a className="text-fg underline-offset-2 hover:underline" href={REPO_URL} target="_blank" rel="noreferrer">
            github.com/its-me-kyro/AdventOfCode
          </a>
          . If this archive is useful, star that repository — that is the home of the project, not a dump of unfinished scripts.
        </p>
        <h2 className="mt-8 text-xl font-semibold">What is published</h2>
        <p className="mt-2 text-muted">
          Every year from 2015 to 2026 and all 25 days can be opened. Source code is shown only for solutions that
          have actually been written. Empty days stay empty on purpose. Puzzle wording stays on adventofcode.com;
          this site links there instead of copying it.
        </p>
        <h2 className="mt-8 text-xl font-semibold">Languages</h2>
        <p className="mt-2 text-muted">
          Python, JavaScript, TypeScript, Rust, C++, and Java. A day can have one language today and more later
          without changing how you browse.
        </p>
      </article>
    </Shell>
  );
}
