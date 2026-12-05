// 2024 Day 1 Part 1: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Sum distances between sorted location lists.
// Approach: Sort each column and sum paired absolute differences.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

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
