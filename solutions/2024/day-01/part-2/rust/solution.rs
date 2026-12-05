// 2024 Day 1 Part 2: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Calculate similarity score.
// Approach: Count right-column frequencies and sum each left value times its frequency.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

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
