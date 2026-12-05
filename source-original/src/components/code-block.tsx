import { Check, Copy } from "lucide-react";
import { useState, type ReactNode } from "react";
import type { LangId } from "@/lib/aoc/catalog";

const KEYWORDS: Record<LangId, string[]> = {
  python: ["from", "import", "def", "return", "for", "in", "if", "else", "elif", "while", "break", "continue", "not", "and", "or", "True", "False", "None", "raise"],
  javascript: ["const", "let", "var", "function", "return", "for", "of", "if", "else", "break", "new", "require"],
  typescript: ["const", "let", "import", "from", "function", "return", "for", "of", "if", "else", "break", "number", "string"],
  rust: ["use", "fn", "let", "mut", "for", "in", "if", "else", "return", "loop", "pub"],
  cpp: ["include", "int", "long", "return", "for", "if", "else", "while", "auto", "std"],
  java: ["import", "public", "class", "static", "void", "long", "int", "for", "if", "else", "return", "new"],
};

function tokenClass(kind: string): string {
  if (kind === "comment") return "text-muted";
  if (kind === "string") return "text-accent";
  if (kind === "keyword") return "font-medium text-fg";
  return "";
}

function highlightLine(line: string, lang: LangId): ReactNode[] {
  const keys = new Set(KEYWORDS[lang]);
  const nodes: React.ReactNode[] = [];
  const re =
    /(#.*|\/\/.*)|("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')|\b[A-Za-z_][A-Za-z0-9_]*\b/g;
  let last = 0;
  let match: RegExpExecArray | null;
  let k = 0;
  while ((match = re.exec(line))) {
    if (match.index > last) nodes.push(line.slice(last, match.index));
    const text = match[0];
    let kind = "plain";
    if (match[1]) kind = "comment";
    else if (match[2]) kind = "string";
    else if (keys.has(text)) kind = "keyword";
    nodes.push(
      <span key={k++} className={tokenClass(kind)}>
        {text}
      </span>,
    );
    last = match.index + text.length;
  }
  if (last < line.length) nodes.push(line.slice(last));
  if (nodes.length === 0) nodes.push(" ");
  return nodes;
}

export function CodeBlock({ code, lang }: { code: string; lang: LangId }) {
  const [copied, setCopied] = useState(false);
  const lines = code.replace(/\n$/, "").split("\n");

  async function copy() {
    try {
      await navigator.clipboard.writeText(code);
      setCopied(true);
      window.setTimeout(() => setCopied(false), 1600);
    } catch {
      setCopied(false);
    }
  }

  return (
    <div className="overflow-hidden rounded-card border border-line bg-surface">
      <div className="flex items-center justify-end border-b border-line px-3 py-2">
        <button
          type="button"
          onClick={copy}
          className="inline-flex h-10 items-center gap-2 rounded-full bg-accent px-3 text-sm font-semibold text-accent-ink"
        >
          {copied ? <Check className="h-4 w-4" /> : <Copy className="h-4 w-4" />}
          {copied ? "Copied" : "Copy code"}
        </button>
      </div>
      <div className="overflow-x-auto">
        <pre className="m-0 p-4 font-mono text-sm leading-6 text-fg">
          {lines.map((line, i) => (
            <div key={i} className="flex">
              <span className="mr-4 w-8 shrink-0 select-none text-right text-muted">{i + 1}</span>
              <code className="whitespace-pre">{highlightLine(line, lang)}</code>
            </div>
          ))}
        </pre>
      </div>
    </div>
  );
}
