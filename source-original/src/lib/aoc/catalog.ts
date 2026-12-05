export const FIRST_YEAR = 2015;
export const LAST_YEAR = 2026;
/** Days of 2026 that have been released as of 4 Dec 2026 (AoC unlocks at midnight US Eastern). */
export const RELEASED_2026 = 4;

export const LANGUAGES = [
  { id: "python", label: "Python", file: "solution.py", run: "python solution.py" },
  { id: "javascript", label: "JavaScript", file: "solution.js", run: "node solution.js" },
  { id: "typescript", label: "TypeScript", file: "solution.ts", run: "npx tsx solution.ts" },
  { id: "rust", label: "Rust", file: "solution.rs", run: "rustc solution.rs -o solution && ./solution" },
  { id: "cpp", label: "C++", file: "solution.cpp", run: "g++ -std=c++17 -O2 solution.cpp -o solution && ./solution" },
  { id: "java", label: "Java", file: "Solution.java", run: "javac Solution.java && java Solution" },
] as const;

export type LangId = (typeof LANGUAGES)[number]["id"];

export const REPO_URL = "https://github.com/its-me-kyro/AdventOfCode";
export const AUTHOR_URL = "https://github.com/its-me-kyro";

export function years(): number[] {
  const list: number[] = [];
  for (let y = LAST_YEAR; y >= FIRST_YEAR; y--) list.push(y);
  return list;
}

export function isReleased(year: number, day: number): boolean {
  if (year < 2026) return day >= 1 && day <= 25;
  if (year > 2026) return false;
  return day >= 1 && day <= RELEASED_2026;
}

export function puzzleUrl(year: number, day: number): string {
  return `https://adventofcode.com/${year}/day/${day}`;
}

export type TaskNote = { year: number; day: number; note: string };

/** Original one-line descriptions of the algorithm. Not the official puzzle text. */
export const NOTES: TaskNote[] = [
  { year: 2015, day: 1, note: "Walk a string of up and down steps. Report the final floor, then the first step that reaches the basement." },
  { year: 2015, day: 2, note: "Each present is a box. Sum wrapping paper with slack, then ribbon plus a bow." },
  { year: 2015, day: 3, note: "Follow grid moves and count distinct houses, then split the moves between two walkers." },
  { year: 2016, day: 1, note: "Follow left and right turns on a grid. Report the taxicab distance, then the first place visited twice." },
  { year: 2017, day: 1, note: "Sum digits that match the next digit, then digits that match the one halfway around." },
  { year: 2018, day: 1, note: "Apply a list of frequency changes. Report the total, then the first frequency seen twice." },
  { year: 2019, day: 1, note: "Turn each module mass into fuel, then keep adding fuel for the fuel itself." },
  { year: 2020, day: 1, note: "Find two entries that sum to 2020, then three, and multiply them." },
  { year: 2021, day: 1, note: "Count how often a depth reading increases, then how often a three-reading window increases." },
  { year: 2021, day: 2, note: "Steer a submarine from a course list, first without aim and then with it." },
  { year: 2022, day: 1, note: "Group calorie totals by elf. Report the largest, then the sum of the top three." },
  { year: 2022, day: 2, note: "Score a rock-paper-scissors guide, first as shapes and then as win/draw/lose instructions." },
  { year: 2023, day: 1, note: "Build a two-digit number from the first and last digit on each line, including spelled digits." },
  { year: 2024, day: 1, note: "Pair two sorted location lists. Sum the distances, then a similarity score." },
];

export function noteFor(year: number, day: number): string | undefined {
  return NOTES.find((n) => n.year === year && n.day === day)?.note;
}
