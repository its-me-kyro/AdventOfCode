import { createFileRoute, Link, notFound } from "@tanstack/react-router";
import { Shell } from "@/components/shell";
import { isReleased, LANGUAGES, type LangId } from "@/lib/aoc/catalog";
import { languagesFor } from "@/lib/aoc/solutions";

const LANGS = new Set(LANGUAGES.map((l) => l.id));

export const Route = createFileRoute("/year/$year/")({
  validateSearch: (search: Record<string, unknown>) => {
    const lang = typeof search.lang === "string" && (search.lang === "all" || LANGS.has(search.lang as LangId))
      ? search.lang
      : "all";
    return { lang };
  },
  component: YearPage,
});

function YearPage() {
  const { year: yearParam } = Route.useParams();
  const { lang } = Route.useSearch();
  const year = Number(yearParam);
  if (!Number.isInteger(year) || year < 2015 || year > 2026) throw notFound();
  const filter = lang === "all" ? undefined : (lang as LangId);

  return (
    <Shell>
      <div className="mx-auto max-w-6xl px-4 py-10">
        <p className="text-sm text-muted">
          <Link to="/" className="hover:text-fg">Explorer</Link>
          <span> / {year}</span>
        </p>
        <h1 className="mt-2 text-4xl font-semibold tracking-tight">{year}</h1>
        <p className="mt-2 max-w-2xl text-muted">
          All 25 days. A day lists Part 1 and Part 2 when a solution is published.
          {year === 2026 ? " Days after 4 December 2026 are not released yet." : ""}
        </p>
        <div className="mt-6 grid grid-cols-2 gap-3 sm:grid-cols-3 lg:grid-cols-5">
          {Array.from({ length: 25 }, (_, i) => i + 1).map((day) => {
            const released = isReleased(year, day);
            const p1 = released && languagesFor(year, day, 1).some((l) => !filter || l === filter);
            const p2 = released && languagesFor(year, day, 2).some((l) => !filter || l === filter);
            return (
              <Link
                key={day}
                to="/year/$year/day/$day"
                params={{ year: String(year), day: String(day) }}
                search={{ lang, part: 1 }}
                className="rounded-card border border-line bg-surface p-3 hover:border-accent"
              >
                <p className="text-lg font-semibold">Day {String(day).padStart(2, "0")}</p>
                <p className="mt-1 text-xs text-muted">
                  {!released ? "Not released" : `${p1 ? "Part 1" : "—"} · ${p2 ? "Part 2" : "—"}`}
                </p>
              </Link>
            );
          })}
        </div>
      </div>
    </Shell>
  );
}
