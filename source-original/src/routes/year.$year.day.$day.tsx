import { createFileRoute, Link, notFound } from "@tanstack/react-router";
import { useMemo } from "react";
import { ExternalLink } from "lucide-react";
import { CodeBlock } from "@/components/code-block";
import { Shell } from "@/components/shell";
import {
  isReleased,
  LANGUAGES,
  noteFor,
  puzzleUrl,
  type LangId,
} from "@/lib/aoc/catalog";
import { getSolution, languagesFor, type Part } from "@/lib/aoc/solutions";

const LANGS = new Set<string>(LANGUAGES.map((l) => l.id));

export const Route = createFileRoute("/year/$year/day/$day")({
  validateSearch: (search: Record<string, unknown>): { lang: string; part: Part } => {
    const lang = typeof search.lang === "string" && (search.lang === "all" || LANGS.has(search.lang))
      ? search.lang
      : "python";
    const part: Part = search.part === 2 || search.part === "2" ? 2 : 1;
    return { lang, part };
  },
  component: DayPage,
});

const INPUT_HELP: Record<LangId, string> = {
  python: "Save your personal puzzle input as input.txt next to the script, then run python solution.py. Do not commit that file.",
  javascript: "Save your personal puzzle input as input.txt next to the script, then run node solution.js. Do not commit that file.",
  typescript: "Save your personal puzzle input as input.txt next to the script, then run npx tsx solution.ts. Do not commit that file.",
  rust: "Save your personal puzzle input as input.txt next to the program, then compile and run it. You can also adapt the reader to take standard input.",
  cpp: "Save your personal puzzle input as input.txt next to the binary, then compile with g++ -std=c++17 and run it.",
  java: "Save your personal puzzle input as input.txt next to Solution.java, then compile and run the class. Do not commit that file.",
};

function DayPage() {
  const { year: yearParam, day: dayParam } = Route.useParams();
  const search = Route.useSearch();
  const navigate = Route.useNavigate();
  const year = Number(yearParam);
  const day = Number(dayParam);
  if (!Number.isInteger(year) || year < 2015 || year > 2026) throw notFound();
  if (!Number.isInteger(day) || day < 1 || day > 25) throw notFound();

  const released = isReleased(year, day);
  const part = search.part;
  const available = useMemo(
    () => (released ? languagesFor(year, day, part) : []),
    [released, year, day, part],
  );
  const preferred = (search.lang === "all" ? "python" : search.lang) as LangId;
  const lang: LangId = available.includes(preferred)
    ? preferred
    : available[0] ?? "python";
  const solution = released ? getSolution(year, day, part, lang) : undefined;
  const meta = LANGUAGES.find((item) => item.id === lang)!;
  const note = noteFor(year, day);

  function setPart(next: Part) {
    void navigate({ search: { lang: search.lang, part: next } });
  }
  function setLang(next: LangId) {
    void navigate({ search: { lang: next, part } });
  }

  return (
    <Shell>
      <div className="mx-auto max-w-6xl px-4 py-10">
        <p className="text-sm text-muted">
          <Link to="/" className="hover:text-fg">Explorer</Link>
          {" / "}
          <Link to="/year/$year" params={{ year: String(year) }} search={{ lang: search.lang }} className="hover:text-fg">
            {year}
          </Link>
          {" / "}
          Day {String(day).padStart(2, "0")}
        </p>
        <div className="mt-3 flex flex-wrap items-end justify-between gap-3">
          <h1 className="text-4xl font-semibold tracking-tight">
            {year} · Day {String(day).padStart(2, "0")}
          </h1>
          <a
            href={puzzleUrl(year, day)}
            target="_blank"
            rel="noreferrer"
            className="inline-flex h-10 items-center gap-2 rounded-full border border-line px-3 text-sm font-semibold"
          >
            Puzzle page
            <ExternalLink className="h-4 w-4" />
          </a>
        </div>
        {note && <p className="mt-3 max-w-2xl text-muted">{note}</p>}

        {!released ? (
          <div className="mt-8 rounded-card border border-line bg-surface p-6">
            <h2 className="text-lg font-semibold">Not released yet</h2>
            <p className="mt-2 text-muted">
              Advent of Code unlocks this day later in December {year}. Nothing is published before the puzzle exists.
            </p>
          </div>
        ) : (
          <>
            <div className="mt-6 flex flex-wrap gap-2">
              {([1, 2] as Part[]).map((item) => (
                <button
                  key={item}
                  type="button"
                  onClick={() => setPart(item)}
                  className={`h-10 rounded-full px-4 text-sm font-semibold ${
                    part === item ? "bg-accent text-accent-ink" : "border border-line text-fg"
                  }`}
                >
                  Part {item}
                </button>
              ))}
            </div>

            <div className="mt-4 flex flex-wrap gap-2">
              {LANGUAGES.map((item) => {
                const has = available.includes(item.id);
                return (
                  <button
                    key={item.id}
                    type="button"
                    disabled={!has}
                    onClick={() => setLang(item.id)}
                    className={`h-10 rounded-full px-3 text-sm font-medium ${
                      lang === item.id && has
                        ? "bg-surface-2 text-fg"
                        : "border border-line text-muted"
                    } disabled:opacity-40`}
                  >
                    {item.label}
                  </button>
                );
              })}
            </div>

            {solution ? (
              <div className="mt-6 grid gap-4">
                <div className="flex flex-wrap items-center justify-between gap-2">
                  <p className="text-sm font-semibold">{meta.label}</p>
                  <p className="font-mono text-xs text-muted">{meta.run}</p>
                </div>
                <CodeBlock code={solution.code} lang={lang} />
                <div className="rounded-card border border-line bg-surface p-4">
                  <h2 className="text-sm font-semibold">Your puzzle input</h2>
                  <p className="mt-2 text-sm text-muted">{INPUT_HELP[lang]}</p>
                  <p className="mt-2 text-sm text-muted">
                    Place <span className="font-mono text-fg">input.txt</span> beside the file. The site never stores private inputs.
                  </p>
                </div>
              </div>
            ) : (
              <div className="mt-6 rounded-card border border-line bg-surface p-6">
                <h2 className="text-lg font-semibold">No published solution for this part yet</h2>
                <p className="mt-2 max-w-2xl text-muted">
                  The day is in the catalog so you can browse the full calendar. A solution is listed only after it is written.
                  Try another language, or open a day that already has code — the home page lists the latest ones.
                </p>
              </div>
            )}
          </>
        )}
      </div>
    </Shell>
  );
}
