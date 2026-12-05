import { createFileRoute, Link } from "@tanstack/react-router";
import { useMemo, useState } from "react";
import { Search, Star } from "lucide-react";
import { Shell } from "@/components/shell";
import { LANGUAGES, REPO_URL, years, type LangId } from "@/lib/aoc/catalog";
import { publishedCount, publishedDays, recentSolutions } from "@/lib/aoc/solutions";

export const Route = createFileRoute("/")({ component: Home });

function Home() {
  const [query, setQuery] = useState("");
  const [lang, setLang] = useState<LangId | "all">("all");
  const yearList = years();
  const totalParts = publishedCount();
  const recent = recentSolutions(6);

  const filteredYears = useMemo(() => {
    const q = query.trim().toLowerCase();
    return yearList.filter((year) => {
      if (!q) return true;
      if (String(year).includes(q)) return true;
      const dayMatch = q.match(/day\s*(\d+)/);
      if (dayMatch) return true;
      return `year ${year}`.includes(q);
    });
  }, [query, yearList]);

  const jumpedDay = query.trim().match(/(?:day\s*)?(\d{1,2})/);
  const jumpedYear = query.trim().match(/\b(20\d{2}|2015|2016|2017|2018|2019)\b/);

  return (
    <Shell>
      <section className="mx-auto max-w-6xl px-4 py-12 sm:py-16">
        <p className="text-sm font-semibold uppercase tracking-widest text-accent">Advent of Code</p>
        <h1 className="mt-2 max-w-3xl text-4xl font-semibold tracking-tight sm:text-5xl">
          Browse every year, day, and part.
        </h1>
        <p className="mt-4 max-w-2xl text-muted">
          A solution archive by Kyro. Pick a year, open a day, choose a part and a language,
          then copy the code and run it on your own puzzle input.
        </p>
        <div className="mt-6 flex flex-wrap gap-3">
          <a
            href={REPO_URL}
            target="_blank"
            rel="noreferrer"
            className="inline-flex h-11 items-center gap-2 rounded-full bg-accent px-4 text-sm font-semibold text-accent-ink"
          >
            <Star className="h-4 w-4" />
            Star its-me-kyro/AdventOfCode
          </a>
          <a href="#years" className="inline-flex h-11 items-center rounded-full border border-line px-4 text-sm font-semibold">
            Jump to years
          </a>
        </div>

        <div className="mt-8 grid grid-cols-2 gap-3 sm:grid-cols-4">
          <Stat label="Catalog years" value="12" />
          <Stat label="Puzzle days" value="300" />
          <Stat label="Published parts" value={String(totalParts)} />
          <Stat label="Languages" value={String(LANGUAGES.length)} />
        </div>
      </section>

      <section className="mx-auto max-w-6xl px-4 pb-6">
        <div className="rounded-card border border-line bg-surface p-4 sm:p-5">
          <div className="flex flex-col gap-3 sm:flex-row">
            <label className="relative flex-1">
              <span className="sr-only">Search</span>
              <Search className="pointer-events-none absolute left-3 top-1/2 h-4 w-4 -translate-y-1/2 text-muted" />
              <input
                value={query}
                onChange={(e) => setQuery(e.target.value)}
                placeholder="Search a year, like 2024 or day 1"
                className="h-11 w-full rounded-full border border-line bg-bg pl-10 pr-4 text-sm text-fg outline-none"
              />
            </label>
            <label className="flex items-center gap-2 text-sm text-muted">
              Language
              <select
                value={lang}
                onChange={(e) => setLang(e.target.value as LangId | "all")}
                className="h-11 rounded-full border border-line bg-bg px-3 text-fg"
              >
                <option value="all">All</option>
                {LANGUAGES.map((item) => (
                  <option key={item.id} value={item.id}>{item.label}</option>
                ))}
              </select>
            </label>
          </div>
          {jumpedYear && jumpedDay && Number(jumpedDay[1]) >= 1 && Number(jumpedDay[1]) <= 25 && (
            <Link
              to="/year/$year/day/$day"
              params={{ year: jumpedYear[1], day: String(Number(jumpedDay[1])) }}
              search={{ lang, part: 1 }}
              className="mt-3 inline-flex text-sm font-semibold text-accent"
            >
              Open {jumpedYear[1]} day {Number(jumpedDay[1])}
            </Link>
          )}
        </div>
      </section>

      <section className="mx-auto max-w-6xl px-4 pb-10">
        <h2 className="text-lg font-semibold">Recently published</h2>
        <div className="mt-3 grid gap-3 sm:grid-cols-2 lg:grid-cols-3">
          {recent.map((item) => (
            <Link
              key={`${item.year}-${item.day}-${item.part}`}
              to="/year/$year/day/$day"
              params={{ year: String(item.year), day: String(item.day) }}
              search={{ part: item.part, lang }}
              className="rounded-card border border-line bg-surface p-4 hover:border-accent"
            >
              <p className="text-sm text-muted">{item.year}</p>
              <p className="text-lg font-semibold">Day {String(item.day).padStart(2, "0")} · Part {item.part}</p>
            </Link>
          ))}
        </div>
      </section>

      <section id="years" className="mx-auto max-w-6xl px-4 pb-16">
        <h2 className="text-lg font-semibold">Years</h2>
        <p className="mt-1 text-sm text-muted">Every December from 2015 through 2026. Open a year to see all 25 days.</p>
        <div className="mt-4 grid gap-3 sm:grid-cols-2 lg:grid-cols-3">
          {filteredYears.map((year) => {
            const done = publishedDays(year);
            return (
              <Link
                key={year}
                to="/year/$year"
                params={{ year: String(year) }}
                search={{ lang }}
                className="rounded-card border border-line bg-surface p-4 hover:border-accent"
              >
                <div className="flex items-baseline justify-between">
                  <span className="text-2xl font-semibold">{year}</span>
                  <span className="text-sm text-muted">{done} / 25 days with code</span>
                </div>
                <div className="mt-3 h-1.5 overflow-hidden rounded-full bg-surface-2">
                  <div className="h-full bg-accent" style={{ width: `${(done / 25) * 100}%` }} />
                </div>
              </Link>
            );
          })}
        </div>
      </section>
    </Shell>
  );
}

function Stat({ label, value }: { label: string; value: string }) {
  return (
    <div className="rounded-card border border-line bg-surface px-4 py-3">
      <p className="text-2xl font-semibold text-accent">{value}</p>
      <p className="text-xs uppercase tracking-wide text-muted">{label}</p>
    </div>
  );
}
