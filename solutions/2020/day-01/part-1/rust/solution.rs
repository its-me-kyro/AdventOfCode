// 2020 Day 1 Part 1: Report Repair
// Original story: https://adventofcode.com/2020/day/1
// Problem: Find two entries totaling 2020 and multiply.
// Approach: Scan values using complement hash set.
// Provenance: Corrected implementation; original retained in source-original
// Version: 26.5.1

use std::collections::HashSet;
use std::fs;
fn main() {
    let text=fs::read_to_string("input.txt").expect("input.txt");
    let mut seen=HashSet::<i64>::new();
    for n in text.split_whitespace().map(|s|s.parse::<i64>().unwrap()) {
        if seen.contains(&(2020-n)) { println!("{}",n*(2020-n)); return; }
        seen.insert(n);
    }
}
