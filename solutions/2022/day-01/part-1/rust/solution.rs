// 2022 Day 1 Part 1: Calorie Counting
// Original story: https://adventofcode.com/2022/day/1
// Problem: Find highest elf calorie total.
// Approach: Split groups at blank lines and sum each.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let best = text.trim().split("\n\n").map(|b| b.lines().map(|l| l.parse::<i64>().unwrap()).sum::<i64>()).max().unwrap();
    println!("{best}");
}
