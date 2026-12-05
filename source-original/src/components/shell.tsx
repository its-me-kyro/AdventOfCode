import { Link } from "@tanstack/react-router";
import { Moon, Star, Sun } from "lucide-react";
import { useEffect, useState, type ReactNode } from "react";
import { AUTHOR_URL, REPO_URL } from "@/lib/aoc/catalog";

function useTheme() {
  const [theme, setTheme] = useState<"dark" | "light">("dark");
  useEffect(() => {
    const current = document.documentElement.dataset.theme === "light" ? "light" : "dark";
    setTheme(current);
  }, []);
  function toggle() {
    const next = theme === "dark" ? "light" : "dark";
    document.documentElement.dataset.theme = next;
    localStorage.setItem("aoc-theme", next);
    setTheme(next);
  }
  return { theme, toggle };
}

export function Shell({ children }: { children: ReactNode }) {
  const { theme, toggle } = useTheme();
  return (
    <div className="min-h-screen bg-bg text-fg">
      <header className="sticky top-0 z-20 border-b border-line bg-bg/90 backdrop-blur">
        <div className="mx-auto flex h-16 max-w-6xl items-center justify-between gap-4 px-4">
          <Link to="/" className="flex items-center gap-2 font-semibold tracking-tight text-fg">
            <span className="grid h-8 w-8 place-items-center rounded-full bg-accent text-sm font-bold text-accent-ink">
              A
            </span>
            AoC Archive
          </Link>
          <nav className="hidden items-center gap-6 text-sm text-muted sm:flex">
            <Link to="/" className="hover:text-fg">Explorer</Link>
            <Link to="/about" className="hover:text-fg">About</Link>
            <a href={REPO_URL} target="_blank" rel="noreferrer" className="hover:text-fg">GitHub</a>
          </nav>
          <div className="flex items-center gap-2">
            <a
              href={REPO_URL}
              target="_blank"
              rel="noreferrer"
              className="inline-flex h-10 items-center gap-1.5 rounded-full bg-accent px-3 text-sm font-semibold text-accent-ink"
            >
              <Star className="h-4 w-4" />
              Star repo
            </a>
            <button
              type="button"
              onClick={toggle}
              aria-label={theme === "dark" ? "Switch to light mode" : "Switch to dark mode"}
              className="grid h-10 w-10 place-items-center rounded-full border border-line text-fg"
            >
              {theme === "dark" ? <Sun className="h-4 w-4" /> : <Moon className="h-4 w-4" />}
            </button>
          </div>
        </div>
      </header>
      <main>{children}</main>
      <footer className="border-t border-line">
        <div className="mx-auto flex max-w-6xl flex-col items-center gap-3 px-4 py-8 text-center text-sm text-muted">
          <p>
            Made by{" "}
            <a href={AUTHOR_URL} className="text-fg underline-offset-2 hover:underline" target="_blank" rel="noreferrer">
              Kyro
            </a>
            {" · "}© {new Date().getFullYear()} Kyro · MIT
          </p>
          <div className="flex flex-wrap justify-center gap-4">
            <a href={REPO_URL} target="_blank" rel="noreferrer" className="hover:text-fg">GitHub</a>
            <Link to="/license" className="hover:text-fg">License</Link>
            <Link to="/privacy" className="hover:text-fg">Privacy</Link>
            <Link to="/about" className="hover:text-fg">About</Link>
            <a href="https://adventofcode.com" target="_blank" rel="noreferrer" className="hover:text-fg">
              Advent of Code
            </a>
          </div>
        </div>
      </footer>
    </div>
  );
}
