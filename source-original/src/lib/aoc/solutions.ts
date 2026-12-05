import type { LangId } from "./catalog";

export type Part = 1 | 2;

export type Solution = {
  year: number;
  day: number;
  part: Part;
  lang: LangId;
  code: string;
};

function sol(
  year: number,
  day: number,
  part: Part,
  lang: LangId,
  code: string,
): Solution {
  return { year, day, part, lang, code: code.trim() + "\n" };
}

const py = (year: number, day: number, part: Part, code: string) =>
  sol(year, day, part, "python", code);
const js = (year: number, day: number, part: Part, code: string) =>
  sol(year, day, part, "javascript", code);
const ts = (year: number, day: number, part: Part, code: string) =>
  sol(year, day, part, "typescript", code);
const rs = (year: number, day: number, part: Part, code: string) =>
  sol(year, day, part, "rust", code);
const cpp = (year: number, day: number, part: Part, code: string) =>
  sol(year, day, part, "cpp", code);
const java = (year: number, day: number, part: Part, code: string) =>
  sol(year, day, part, "java", code);

export const SOLUTIONS: Solution[] = [
  // ── 2015 day 1 ──────────────────────────────────────────
  py(2015, 1, 1, `
from pathlib import Path
data = Path("input.txt").read_text().strip()
print(data.count("(") - data.count(")"))
`),
  py(2015, 1, 2, `
from pathlib import Path
data = Path("input.txt").read_text().strip()
floor = 0
for i, ch in enumerate(data, start=1):
    floor += 1 if ch == "(" else -1
    if floor == -1:
        print(i)
        break
`),
  js(2015, 1, 1, `
const fs = require("fs");
const data = fs.readFileSync("input.txt", "utf8").trim();
let up = 0, down = 0;
for (const ch of data) ch === "(" ? up++ : down++;
console.log(up - down);
`),
  js(2015, 1, 2, `
const fs = require("fs");
const data = fs.readFileSync("input.txt", "utf8").trim();
let floor = 0;
for (let i = 0; i < data.length; i++) {
  floor += data[i] === "(" ? 1 : -1;
  if (floor === -1) {
    console.log(i + 1);
    break;
  }
}
`),
  ts(2015, 1, 1, `
import { readFileSync } from "node:fs";
const data = readFileSync("input.txt", "utf8").trim();
const up = [...data].filter((c) => c === "(").length;
console.log(up - (data.length - up));
`),
  ts(2015, 1, 2, `
import { readFileSync } from "node:fs";
const data = readFileSync("input.txt", "utf8").trim();
let floor = 0;
for (let i = 0; i < data.length; i++) {
  floor += data[i] === "(" ? 1 : -1;
  if (floor === -1) {
    console.log(i + 1);
    break;
  }
}
`),
  rs(2015, 1, 1, `
use std::fs;
fn main() {
    let data = fs::read_to_string("input.txt").expect("input.txt");
    let floor = data.chars().fold(0, |acc, c| acc + if c == '(' { 1 } else if c == ')' { -1 } else { 0 });
    println!("{floor}");
}
`),
  rs(2015, 1, 2, `
use std::fs;
fn main() {
    let data = fs::read_to_string("input.txt").expect("input.txt");
    let mut floor = 0;
    for (i, c) in data.chars().enumerate() {
        floor += if c == '(' { 1 } else if c == ')' { -1 } else { 0 };
        if floor == -1 {
            println!("{}", i + 1);
            return;
        }
    }
}
`),
  cpp(2015, 1, 1, `
#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::string data;
    std::getline(in, data);
    int floor = 0;
    for (char c : data) floor += c == '(' ? 1 : c == ')' ? -1 : 0;
    std::cout << floor << "\\n";
}
`),
  cpp(2015, 1, 2, `
#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::string data;
    std::getline(in, data);
    int floor = 0;
    for (size_t i = 0; i < data.size(); ++i) {
        floor += data[i] == '(' ? 1 : data[i] == ')' ? -1 : 0;
        if (floor == -1) { std::cout << (i + 1) << "\\n"; return 0; }
    }
}
`),
  java(2015, 1, 1, `
import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String data = Files.readString(Path.of("input.txt")).trim();
        int floor = 0;
        for (int i = 0; i < data.length(); i++) {
            char c = data.charAt(i);
            if (c == '(') floor++;
            else if (c == ')') floor--;
        }
        System.out.println(floor);
    }
}
`),
  java(2015, 1, 2, `
import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String data = Files.readString(Path.of("input.txt")).trim();
        int floor = 0;
        for (int i = 0; i < data.length(); i++) {
            char c = data.charAt(i);
            if (c == '(') floor++;
            else if (c == ')') floor--;
            if (floor == -1) { System.out.println(i + 1); return; }
        }
    }
}
`),

  // ── 2015 day 2 ──────────────────────────────────────────
  py(2015, 2, 1, `
from pathlib import Path
total = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    l, w, h = sorted(int(x) for x in line.split("x"))
    total += 2 * (l * w + w * h + h * l) + l * w
print(total)
`),
  py(2015, 2, 2, `
from pathlib import Path
total = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    l, w, h = sorted(int(x) for x in line.split("x"))
    total += 2 * (l + w) + l * w * h
print(total)
`),
  js(2015, 2, 1, `
const fs = require("fs");
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [l, w, h] = line.split("x").map(Number).sort((a, b) => a - b);
  total += 2 * (l * w + w * h + h * l) + l * w;
}
console.log(total);
`),
  js(2015, 2, 2, `
const fs = require("fs");
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [l, w, h] = line.split("x").map(Number).sort((a, b) => a - b);
  total += 2 * (l + w) + l * w * h;
}
console.log(total);
`),

  // ── 2015 day 3 ──────────────────────────────────────────
  py(2015, 3, 1, `
from pathlib import Path
moves = Path("input.txt").read_text().strip()
dirs = {"^": (0, 1), "v": (0, -1), ">": (1, 0), "<": (-1, 0)}
x = y = 0
seen = {(0, 0)}
for ch in moves:
    dx, dy = dirs[ch]
    x += dx
    y += dy
    seen.add((x, y))
print(len(seen))
`),
  py(2015, 3, 2, `
from pathlib import Path
moves = Path("input.txt").read_text().strip()
dirs = {"^": (0, 1), "v": (0, -1), ">": (1, 0), "<": (-1, 0)}
pos = [(0, 0), (0, 0)]
seen = {(0, 0)}
for i, ch in enumerate(moves):
    dx, dy = dirs[ch]
    who = i % 2
    x, y = pos[who]
    pos[who] = (x + dx, y + dy)
    seen.add(pos[who])
print(len(seen))
`),
  js(2015, 3, 1, `
const fs = require("fs");
const moves = fs.readFileSync("input.txt", "utf8").trim();
const dir = { "^": [0, 1], v: [0, -1], ">": [1, 0], "<": [-1, 0] };
let x = 0, y = 0;
const seen = new Set(["0,0"]);
for (const ch of moves) {
  const [dx, dy] = dir[ch];
  x += dx; y += dy;
  seen.add(x + "," + y);
}
console.log(seen.size);
`),
  js(2015, 3, 2, `
const fs = require("fs");
const moves = fs.readFileSync("input.txt", "utf8").trim();
const dir = { "^": [0, 1], v: [0, -1], ">": [1, 0], "<": [-1, 0] };
const pos = [[0, 0], [0, 0]];
const seen = new Set(["0,0"]);
for (let i = 0; i < moves.length; i++) {
  const [dx, dy] = dir[moves[i]];
  const who = i % 2;
  pos[who][0] += dx;
  pos[who][1] += dy;
  seen.add(pos[who][0] + "," + pos[who][1]);
}
console.log(seen.size);
`),

  // ── 2016 day 1 ──────────────────────────────────────────
  py(2016, 1, 1, `
from pathlib import Path
steps = Path("input.txt").read_text().strip().split(", ")
dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
d = x = y = 0
for step in steps:
    d = (d + (1 if step[0] == "R" else -1)) % 4
    dist = int(step[1:])
    dx, dy = dirs[d]
    x += dx * dist
    y += dy * dist
print(abs(x) + abs(y))
`),
  py(2016, 1, 2, `
from pathlib import Path
steps = Path("input.txt").read_text().strip().split(", ")
dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
d = x = y = 0
seen = {(0, 0)}
for step in steps:
    d = (d + (1 if step[0] == "R" else -1)) % 4
    dx, dy = dirs[d]
    for _ in range(int(step[1:])):
        x += dx
        y += dy
        if (x, y) in seen:
            print(abs(x) + abs(y))
            raise SystemExit
        seen.add((x, y))
`),
  js(2016, 1, 1, `
const fs = require("fs");
const steps = fs.readFileSync("input.txt", "utf8").trim().split(", ");
const dirs = [[0, 1], [1, 0], [0, -1], [-1, 0]];
let d = 0, x = 0, y = 0;
for (const step of steps) {
  d = (d + (step[0] === "R" ? 1 : 3)) % 4;
  const dist = Number(step.slice(1));
  x += dirs[d][0] * dist;
  y += dirs[d][1] * dist;
}
console.log(Math.abs(x) + Math.abs(y));
`),
  js(2016, 1, 2, `
const fs = require("fs");
const steps = fs.readFileSync("input.txt", "utf8").trim().split(", ");
const dirs = [[0, 1], [1, 0], [0, -1], [-1, 0]];
let d = 0, x = 0, y = 0;
const seen = new Set(["0,0"]);
outer: for (const step of steps) {
  d = (d + (step[0] === "R" ? 1 : 3)) % 4;
  const dist = Number(step.slice(1));
  for (let i = 0; i < dist; i++) {
    x += dirs[d][0];
    y += dirs[d][1];
    const key = x + "," + y;
    if (seen.has(key)) { console.log(Math.abs(x) + Math.abs(y)); break outer; }
    seen.add(key);
  }
}
`),

  // ── 2017 day 1 ──────────────────────────────────────────
  py(2017, 1, 1, `
from pathlib import Path
s = Path("input.txt").read_text().strip()
n = len(s)
print(sum(int(s[i]) for i in range(n) if s[i] == s[(i + 1) % n]))
`),
  py(2017, 1, 2, `
from pathlib import Path
s = Path("input.txt").read_text().strip()
n = len(s)
half = n // 2
print(sum(int(s[i]) for i in range(n) if s[i] == s[(i + half) % n]))
`),
  js(2017, 1, 1, `
const fs = require("fs");
const s = fs.readFileSync("input.txt", "utf8").trim();
let total = 0;
for (let i = 0; i < s.length; i++) {
  if (s[i] === s[(i + 1) % s.length]) total += Number(s[i]);
}
console.log(total);
`),
  js(2017, 1, 2, `
const fs = require("fs");
const s = fs.readFileSync("input.txt", "utf8").trim();
const half = s.length / 2;
let total = 0;
for (let i = 0; i < s.length; i++) {
  if (s[i] === s[(i + half) % s.length]) total += Number(s[i]);
}
console.log(total);
`),

  // ── 2018 day 1 ──────────────────────────────────────────
  py(2018, 1, 1, `
from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
print(sum(nums))
`),
  py(2018, 1, 2, `
from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
seen = {0}
freq = 0
while True:
    for n in nums:
        freq += n
        if freq in seen:
            print(freq)
            raise SystemExit
        seen.add(freq)
`),
  js(2018, 1, 1, `
const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\\n").map(Number);
console.log(nums.reduce((a, b) => a + b, 0));
`),
  js(2018, 1, 2, `
const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\\n").map(Number);
const seen = new Set([0]);
let freq = 0;
outer: while (true) {
  for (const n of nums) {
    freq += n;
    if (seen.has(freq)) { console.log(freq); break outer; }
    seen.add(freq);
  }
}
`),

  // ── 2019 day 1 ──────────────────────────────────────────
  py(2019, 1, 1, `
from pathlib import Path
def fuel(mass: int) -> int:
    return mass // 3 - 2
print(sum(fuel(int(line)) for line in Path("input.txt").read_text().splitlines() if line.strip()))
`),
  py(2019, 1, 2, `
from pathlib import Path
def total(mass: int) -> int:
    got = 0
    while True:
        mass = mass // 3 - 2
        if mass <= 0:
            return got
        got += mass
print(sum(total(int(line)) for line in Path("input.txt").read_text().splitlines() if line.strip()))
`),
  js(2019, 1, 1, `
const fs = require("fs");
const lines = fs.readFileSync("input.txt", "utf8").trim().split("\\n");
const fuel = (m) => Math.floor(m / 3) - 2;
console.log(lines.reduce((sum, line) => sum + fuel(Number(line)), 0));
`),
  js(2019, 1, 2, `
const fs = require("fs");
const lines = fs.readFileSync("input.txt", "utf8").trim().split("\\n");
function total(mass) {
  let got = 0;
  while (true) {
    mass = Math.floor(mass / 3) - 2;
    if (mass <= 0) return got;
    got += mass;
  }
}
console.log(lines.reduce((sum, line) => sum + total(Number(line)), 0));
`),
  ts(2019, 1, 1, `
import { readFileSync } from "node:fs";
const lines = readFileSync("input.txt", "utf8").trim().split("\\n");
const fuel = (m: number) => Math.floor(m / 3) - 2;
console.log(lines.reduce((sum, line) => sum + fuel(Number(line)), 0));
`),
  ts(2019, 1, 2, `
import { readFileSync } from "node:fs";
const lines = readFileSync("input.txt", "utf8").trim().split("\\n");
function total(mass: number): number {
  let got = 0;
  while (true) {
    mass = Math.floor(mass / 3) - 2;
    if (mass <= 0) return got;
    got += mass;
  }
}
console.log(lines.reduce((sum, line) => sum + total(Number(line)), 0));
`),
  rs(2019, 1, 1, `
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let sum: i64 = text.lines().filter(|l| !l.is_empty()).map(|l| l.parse::<i64>().unwrap() / 3 - 2).sum();
    println!("{sum}");
}
`),
  rs(2019, 1, 2, `
use std::fs;
fn total(mut mass: i64) -> i64 {
    let mut got = 0;
    loop {
        mass = mass / 3 - 2;
        if mass <= 0 { return got; }
        got += mass;
    }
}
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let sum: i64 = text.lines().filter(|l| !l.is_empty()).map(|l| total(l.parse().unwrap())).sum();
    println!("{sum}");
}
`),
  cpp(2019, 1, 1, `
#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    long long sum = 0, mass;
    while (in >> mass) sum += mass / 3 - 2;
    std::cout << sum << "\\n";
}
`),
  cpp(2019, 1, 2, `
#include <fstream>
#include <iostream>
int main() {
    std::ifstream in("input.txt");
    long long sum = 0, mass;
    while (in >> mass) {
        while (true) {
            mass = mass / 3 - 2;
            if (mass <= 0) break;
            sum += mass;
        }
    }
    std::cout << sum << "\\n";
}
`),
  java(2019, 1, 1, `
import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        long sum = 0;
        for (String line : Files.readString(Path.of("input.txt")).split("\\\\R")) {
            if (line.isBlank()) continue;
            sum += Long.parseLong(line.trim()) / 3 - 2;
        }
        System.out.println(sum);
    }
}
`),
  java(2019, 1, 2, `
import java.nio.file.*;
public class Solution {
    static long total(long mass) {
        long got = 0;
        while (true) {
            mass = mass / 3 - 2;
            if (mass <= 0) return got;
            got += mass;
        }
    }
    public static void main(String[] args) throws Exception {
        long sum = 0;
        for (String line : Files.readString(Path.of("input.txt")).split("\\\\R")) {
            if (line.isBlank()) continue;
            sum += total(Long.parseLong(line.trim()));
        }
        System.out.println(sum);
    }
}
`),

  // ── 2020 day 1 ──────────────────────────────────────────
  py(2020, 1, 1, `
from pathlib import Path
nums = [int(x) for x in Path("input.txt").read_text().split()]
have = set(nums)
for n in nums:
    if 2020 - n in have:
        print(n * (2020 - n))
        break
`),
  py(2020, 1, 2, `
from pathlib import Path
nums = [int(x) for x in Path("input.txt").read_text().split()]
have = set(nums)
for i, a in enumerate(nums):
    for b in nums[i + 1:]:
        c = 2020 - a - b
        if c in have:
            print(a * b * c)
            raise SystemExit
`),
  js(2020, 1, 1, `
const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split(/\\s+/).map(Number);
const have = new Set(nums);
for (const n of nums) {
  if (have.has(2020 - n)) { console.log(n * (2020 - n)); break; }
}
`),
  js(2020, 1, 2, `
const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split(/\\s+/).map(Number);
const have = new Set(nums);
outer: for (let i = 0; i < nums.length; i++) {
  for (let j = i + 1; j < nums.length; j++) {
    const c = 2020 - nums[i] - nums[j];
    if (have.has(c)) { console.log(nums[i] * nums[j] * c); break outer; }
  }
}
`),
  ts(2020, 1, 1, `
import { readFileSync } from "node:fs";
const nums = readFileSync("input.txt", "utf8").trim().split(/\\s+/).map(Number);
const have = new Set(nums);
for (const n of nums) {
  if (have.has(2020 - n)) { console.log(n * (2020 - n)); break; }
}
`),
  rs(2020, 1, 1, `
use std::collections::HashSet;
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let nums: Vec<i64> = text.split_whitespace().map(|s| s.parse().unwrap()).collect();
    let have: HashSet<i64> = nums.iter().copied().collect();
    for n in nums {
        if have.contains(&(2020 - n)) {
            println!("{}", n * (2020 - n));
            return;
        }
    }
}
`),
  cpp(2020, 1, 1, `
#include <fstream>
#include <iostream>
#include <unordered_set>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> nums;
    long long n;
    while (in >> n) nums.push_back(n);
    std::unordered_set<long long> have(nums.begin(), nums.end());
    for (long long a : nums) if (have.count(2020 - a)) { std::cout << a * (2020 - a) << "\\n"; return 0; }
}
`),
  java(2020, 1, 1, `
import java.nio.file.*;
import java.util.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String[] parts = Files.readString(Path.of("input.txt")).trim().split("\\\\s+");
        Set<Long> have = new HashSet<>();
        long[] nums = new long[parts.length];
        for (int i = 0; i < parts.length; i++) { nums[i] = Long.parseLong(parts[i]); have.add(nums[i]); }
        for (long n : nums) if (have.contains(2020 - n)) { System.out.println(n * (2020 - n)); return; }
    }
}
`),

  // ── 2021 day 1 ──────────────────────────────────────────
  py(2021, 1, 1, `
from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
print(sum(b > a for a, b in zip(nums, nums[1:])))
`),
  py(2021, 1, 2, `
from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
windows = [a + b + c for a, b, c in zip(nums, nums[1:], nums[2:])]
print(sum(b > a for a, b in zip(windows, windows[1:])))
`),
  js(2021, 1, 1, `
const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\\n").map(Number);
let count = 0;
for (let i = 1; i < nums.length; i++) if (nums[i] > nums[i - 1]) count++;
console.log(count);
`),
  js(2021, 1, 2, `
const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\\n").map(Number);
let count = 0;
for (let i = 3; i < nums.length; i++) if (nums[i] > nums[i - 3]) count++;
console.log(count);
`),
  ts(2021, 1, 1, `
import { readFileSync } from "node:fs";
const nums = readFileSync("input.txt", "utf8").trim().split("\\n").map(Number);
let count = 0;
for (let i = 1; i < nums.length; i++) if (nums[i] > nums[i - 1]) count++;
console.log(count);
`),
  rs(2021, 1, 1, `
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let nums: Vec<i64> = text.lines().filter(|l| !l.is_empty()).map(|l| l.parse().unwrap()).collect();
    let count = nums.windows(2).filter(|w| w[1] > w[0]).count();
    println!("{count}");
}
`),
  cpp(2021, 1, 1, `
#include <fstream>
#include <iostream>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> nums;
    long long n;
    while (in >> n) nums.push_back(n);
    int count = 0;
    for (size_t i = 1; i < nums.size(); ++i) if (nums[i] > nums[i - 1]) count++;
    std::cout << count << "\\n";
}
`),
  java(2021, 1, 1, `
import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String[] lines = Files.readString(Path.of("input.txt")).trim().split("\\\\R");
        int count = 0;
        long prev = Long.parseLong(lines[0].trim());
        for (int i = 1; i < lines.length; i++) {
            long cur = Long.parseLong(lines[i].trim());
            if (cur > prev) count++;
            prev = cur;
        }
        System.out.println(count);
    }
}
`),

  // ── 2021 day 2 ──────────────────────────────────────────
  py(2021, 2, 1, `
from pathlib import Path
h = depth = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    cmd, n = line.split()
    n = int(n)
    if cmd == "forward":
        h += n
    elif cmd == "down":
        depth += n
    else:
        depth -= n
print(h * depth)
`),
  py(2021, 2, 2, `
from pathlib import Path
h = depth = aim = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    cmd, n = line.split()
    n = int(n)
    if cmd == "forward":
        h += n
        depth += aim * n
    elif cmd == "down":
        aim += n
    else:
        aim -= n
print(h * depth)
`),
  js(2021, 2, 1, `
const fs = require("fs");
let h = 0, depth = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [cmd, raw] = line.split(" ");
  const n = Number(raw);
  if (cmd === "forward") h += n;
  else if (cmd === "down") depth += n;
  else depth -= n;
}
console.log(h * depth);
`),
  js(2021, 2, 2, `
const fs = require("fs");
let h = 0, depth = 0, aim = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [cmd, raw] = line.split(" ");
  const n = Number(raw);
  if (cmd === "forward") { h += n; depth += aim * n; }
  else if (cmd === "down") aim += n;
  else aim -= n;
}
console.log(h * depth);
`),

  // ── 2022 day 1 ──────────────────────────────────────────
  py(2022, 1, 1, `
from pathlib import Path
blocks = Path("input.txt").read_text().strip().split("\\n\\n")
elves = [sum(int(x) for x in block.splitlines()) for block in blocks]
print(max(elves))
`),
  py(2022, 1, 2, `
from pathlib import Path
blocks = Path("input.txt").read_text().strip().split("\\n\\n")
elves = sorted(sum(int(x) for x in block.splitlines()) for block in blocks)
print(sum(elves[-3:]))
`),
  js(2022, 1, 1, `
const fs = require("fs");
const elves = fs.readFileSync("input.txt", "utf8").trim().split("\\n\\n")
  .map((block) => block.split("\\n").reduce((s, n) => s + Number(n), 0));
console.log(Math.max(...elves));
`),
  js(2022, 1, 2, `
const fs = require("fs");
const elves = fs.readFileSync("input.txt", "utf8").trim().split("\\n\\n")
  .map((block) => block.split("\\n").reduce((s, n) => s + Number(n), 0))
  .sort((a, b) => a - b);
console.log(elves.slice(-3).reduce((a, b) => a + b, 0));
`),
  ts(2022, 1, 1, `
import { readFileSync } from "node:fs";
const elves = readFileSync("input.txt", "utf8").trim().split("\\n\\n")
  .map((block) => block.split("\\n").reduce((s, n) => s + Number(n), 0));
console.log(Math.max(...elves));
`),
  rs(2022, 1, 1, `
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let best = text.trim().split("\\n\\n").map(|b| b.lines().map(|l| l.parse::<i64>().unwrap()).sum::<i64>()).max().unwrap();
    println!("{best}");
}
`),
  cpp(2022, 1, 1, `
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::stringstream buf; buf << in.rdbuf();
    std::string text = buf.str();
    long long best = 0, cur = 0;
    std::string line;
    std::istringstream ss(text);
    while (std::getline(ss, line)) {
        if (line.empty()) { best = std::max(best, cur); cur = 0; }
        else cur += std::stoll(line);
    }
    best = std::max(best, cur);
    std::cout << best << "\\n";
}
`),
  java(2022, 1, 1, `
import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        String text = Files.readString(Path.of("input.txt")).trim();
        long best = 0;
        for (String block : text.split("\\\\R\\\\R")) {
            long sum = 0;
            for (String line : block.split("\\\\R")) if (!line.isBlank()) sum += Long.parseLong(line.trim());
            if (sum > best) best = sum;
        }
        System.out.println(best);
    }
}
`),

  // ── 2022 day 2 ──────────────────────────────────────────
  py(2022, 2, 1, `
from pathlib import Path
shape = {"X": 1, "Y": 2, "Z": 3}
win = {("A", "Y"), ("B", "Z"), ("C", "X")}
draw = {("A", "X"), ("B", "Y"), ("C", "Z")}
score = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    score += shape[b]
    if (a, b) in win:
        score += 6
    elif (a, b) in draw:
        score += 3
print(score)
`),
  py(2022, 2, 2, `
from pathlib import Path
# X lose, Y draw, Z win. Shape points depend on what you must play.
play = {
    ("A", "X"): 3, ("A", "Y"): 1, ("A", "Z"): 2,
    ("B", "X"): 1, ("B", "Y"): 2, ("B", "Z"): 3,
    ("C", "X"): 2, ("C", "Y"): 3, ("C", "Z"): 1,
}
outcome = {"X": 0, "Y": 3, "Z": 6}
score = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    score += play[(a, b)] + outcome[b]
print(score)
`),
  js(2022, 2, 1, `
const fs = require("fs");
const shape = { X: 1, Y: 2, Z: 3 };
const win = new Set(["A Y", "B Z", "C X"]);
const draw = new Set(["A X", "B Y", "C Z"]);
let score = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [a, b] = line.split(" ");
  score += shape[b];
  if (win.has(a + " " + b)) score += 6;
  else if (draw.has(a + " " + b)) score += 3;
}
console.log(score);
`),
  js(2022, 2, 2, `
const fs = require("fs");
const play = { "A X": 3, "A Y": 1, "A Z": 2, "B X": 1, "B Y": 2, "B Z": 3, "C X": 2, "C Y": 3, "C Z": 1 };
const outcome = { X: 0, Y: 3, Z: 6 };
let score = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const b = line.split(" ")[1];
  score += play[line] + outcome[b];
}
console.log(score);
`),

  // ── 2023 day 1 ──────────────────────────────────────────
  py(2023, 1, 1, `
from pathlib import Path
total = 0
for line in Path("input.txt").read_text().splitlines():
    digits = [c for c in line if c.isdigit()]
    if digits:
        total += int(digits[0] + digits[-1])
print(total)
`),
  py(2023, 1, 2, `
from pathlib import Path
words = {
    "one": "1", "two": "2", "three": "3", "four": "4", "five": "5",
    "six": "6", "seven": "7", "eight": "8", "nine": "9",
}
def value(line: str) -> int:
    found = []
    for i, ch in enumerate(line):
        if ch.isdigit():
            found.append(ch)
            continue
        for word, digit in words.items():
            if line.startswith(word, i):
                found.append(digit)
                break
    return int(found[0] + found[-1])
print(sum(value(line) for line in Path("input.txt").read_text().splitlines() if line.strip()))
`),
  js(2023, 1, 1, `
const fs = require("fs");
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const digits = line.match(/\\d/g);
  if (digits) total += Number(digits[0] + digits[digits.length - 1]);
}
console.log(total);
`),
  js(2023, 1, 2, `
const fs = require("fs");
const words = { one: "1", two: "2", three: "3", four: "4", five: "5", six: "6", seven: "7", eight: "8", nine: "9" };
function value(line) {
  const found = [];
  for (let i = 0; i < line.length; i++) {
    if (/\\d/.test(line[i])) { found.push(line[i]); continue; }
    for (const [word, digit] of Object.entries(words)) {
      if (line.startsWith(word, i)) { found.push(digit); break; }
    }
  }
  return Number(found[0] + found[found.length - 1]);
}
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) total += value(line);
console.log(total);
`),
  ts(2023, 1, 1, `
import { readFileSync } from "node:fs";
let total = 0;
for (const line of readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const digits = line.match(/\\d/g);
  if (digits) total += Number(digits[0] + digits[digits.length - 1]);
}
console.log(total);
`),
  rs(2023, 1, 1, `
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let mut total = 0;
    for line in text.lines() {
        let digits: Vec<char> = line.chars().filter(|c| c.is_ascii_digit()).collect();
        if digits.is_empty() { continue; }
        let n = format!("{}{}", digits[0], digits[digits.len() - 1]);
        total += n.parse::<i64>().unwrap();
    }
    println!("{total}");
}
`),
  cpp(2023, 1, 1, `
#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::string line;
    long long total = 0;
    while (std::getline(in, line)) {
        char first = 0, last = 0;
        for (char c : line) if (c >= '0' && c <= '9') { if (!first) first = c; last = c; }
        if (first) total += (first - '0') * 10 + (last - '0');
    }
    std::cout << total << "\\n";
}
`),
  java(2023, 1, 1, `
import java.nio.file.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        long total = 0;
        for (String line : Files.readString(Path.of("input.txt")).split("\\\\R")) {
            int first = -1, last = -1;
            for (int i = 0; i < line.length(); i++) {
                char c = line.charAt(i);
                if (c >= '0' && c <= '9') {
                    if (first < 0) first = c - '0';
                    last = c - '0';
                }
            }
            if (first >= 0) total += first * 10L + last;
        }
        System.out.println(total);
    }
}
`),

  // ── 2024 day 1 ──────────────────────────────────────────
  py(2024, 1, 1, `
from pathlib import Path
left, right = [], []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    left.append(int(a))
    right.append(int(b))
left.sort()
right.sort()
print(sum(abs(a - b) for a, b in zip(left, right)))
`),
  py(2024, 1, 2, `
from collections import Counter
from pathlib import Path
left, right = [], []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    left.append(int(a))
    right.append(int(b))
counts = Counter(right)
print(sum(a * counts[a] for a in left))
`),
  js(2024, 1, 1, `
const fs = require("fs");
const left = [], right = [];
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [a, b] = line.trim().split(/\\s+/).map(Number);
  left.push(a); right.push(b);
}
left.sort((a, b) => a - b);
right.sort((a, b) => a - b);
let total = 0;
for (let i = 0; i < left.length; i++) total += Math.abs(left[i] - right[i]);
console.log(total);
`),
  js(2024, 1, 2, `
const fs = require("fs");
const left = [], right = [];
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [a, b] = line.trim().split(/\\s+/).map(Number);
  left.push(a); right.push(b);
}
const counts = new Map();
for (const n of right) counts.set(n, (counts.get(n) || 0) + 1);
let total = 0;
for (const n of left) total += n * (counts.get(n) || 0);
console.log(total);
`),
  ts(2024, 1, 1, `
import { readFileSync } from "node:fs";
const left: number[] = [];
const right: number[] = [];
for (const line of readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [a, b] = line.trim().split(/\\s+/).map(Number);
  left.push(a); right.push(b);
}
left.sort((a, b) => a - b);
right.sort((a, b) => a - b);
console.log(left.reduce((sum, n, i) => sum + Math.abs(n - right[i]), 0));
`),
  ts(2024, 1, 2, `
import { readFileSync } from "node:fs";
const left: number[] = [];
const right: number[] = [];
for (const line of readFileSync("input.txt", "utf8").trim().split("\\n")) {
  const [a, b] = line.trim().split(/\\s+/).map(Number);
  left.push(a); right.push(b);
}
const counts = new Map<number, number>();
for (const n of right) counts.set(n, (counts.get(n) ?? 0) + 1);
console.log(left.reduce((sum, n) => sum + n * (counts.get(n) ?? 0), 0));
`),
  rs(2024, 1, 1, `
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let mut left = Vec::new();
    let mut right = Vec::new();
    for line in text.lines() {
        let mut it = line.split_whitespace();
        if let (Some(a), Some(b)) = (it.next(), it.next()) {
            left.push(a.parse::<i64>().unwrap());
            right.push(b.parse::<i64>().unwrap());
        }
    }
    left.sort_unstable();
    right.sort_unstable();
    let total: i64 = left.iter().zip(right.iter()).map(|(a, b)| (a - b).abs()).sum();
    println!("{total}");
}
`),
  rs(2024, 1, 2, `
use std::collections::HashMap;
use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let mut left = Vec::new();
    let mut counts = HashMap::new();
    for line in text.lines() {
        let mut it = line.split_whitespace();
        if let (Some(a), Some(b)) = (it.next(), it.next()) {
            left.push(a.parse::<i64>().unwrap());
            *counts.entry(b.parse::<i64>().unwrap()).or_insert(0) += 1;
        }
    }
    let total: i64 = left.iter().map(|n| n * counts.get(n).copied().unwrap_or(0)).sum();
    println!("{total}");
}
`),
  cpp(2024, 1, 1, `
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> left, right;
    long long a, b;
    while (in >> a >> b) { left.push_back(a); right.push_back(b); }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());
    long long total = 0;
    for (size_t i = 0; i < left.size(); ++i) total += std::llabs(left[i] - right[i]);
    std::cout << total << "\\n";
}
`),
  cpp(2024, 1, 2, `
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> left;
    std::unordered_map<long long, long long> counts;
    long long a, b;
    while (in >> a >> b) { left.push_back(a); counts[b]++; }
    long long total = 0;
    for (long long n : left) total += n * counts[n];
    std::cout << total << "\\n";
}
`),
  java(2024, 1, 1, `
import java.nio.file.*;
import java.util.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        List<Long> left = new ArrayList<>(), right = new ArrayList<>();
        for (String line : Files.readString(Path.of("input.txt")).split("\\\\R")) {
            if (line.isBlank()) continue;
            String[] p = line.trim().split("\\\\s+");
            left.add(Long.parseLong(p[0]));
            right.add(Long.parseLong(p[1]));
        }
        Collections.sort(left);
        Collections.sort(right);
        long total = 0;
        for (int i = 0; i < left.size(); i++) total += Math.abs(left.get(i) - right.get(i));
        System.out.println(total);
    }
}
`),
  java(2024, 1, 2, `
import java.nio.file.*;
import java.util.*;
public class Solution {
    public static void main(String[] args) throws Exception {
        List<Long> left = new ArrayList<>();
        Map<Long, Long> counts = new HashMap<>();
        for (String line : Files.readString(Path.of("input.txt")).split("\\\\R")) {
            if (line.isBlank()) continue;
            String[] p = line.trim().split("\\\\s+");
            left.add(Long.parseLong(p[0]));
            long b = Long.parseLong(p[1]);
            counts.put(b, counts.getOrDefault(b, 0L) + 1);
        }
        long total = 0;
        for (long n : left) total += n * counts.getOrDefault(n, 0L);
        System.out.println(total);
    }
}
`),
];

const index = new Map<string, Solution>();
for (const item of SOLUTIONS) {
  index.set(`${item.year}-${item.day}-${item.part}-${item.lang}`, item);
}

export function getSolution(year: number, day: number, part: Part, lang: LangId): Solution | undefined {
  return index.get(`${year}-${day}-${part}-${lang}`);
}

export function languagesFor(year: number, day: number, part: Part): LangId[] {
  return SOLUTIONS.filter((s) => s.year === year && s.day === day && s.part === part).map((s) => s.lang);
}

export function publishedCount(year?: number): number {
  const keys = new Set<string>();
  for (const s of SOLUTIONS) {
    if (year !== undefined && s.year !== year) continue;
    keys.add(`${s.year}-${s.day}-${s.part}`);
  }
  return keys.size;
}

export function publishedDays(year: number): number {
  const days = new Set<number>();
  for (const s of SOLUTIONS) if (s.year === year) days.add(s.day);
  return days.size;
}

export function recentSolutions(limit = 8): { year: number; day: number; part: Part }[] {
  const seen = new Set<string>();
  const out: { year: number; day: number; part: Part }[] = [];
  for (let i = SOLUTIONS.length - 1; i >= 0; i--) {
    const s = SOLUTIONS[i];
    const key = `${s.year}-${s.day}-${s.part}`;
    if (seen.has(key)) continue;
    seen.add(key);
    out.push({ year: s.year, day: s.day, part: s.part });
    if (out.length >= limit) break;
  }
  return out;
}
