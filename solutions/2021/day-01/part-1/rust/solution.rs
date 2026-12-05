// 2021 Day 1 Part 1: Sonar Sweep
// Original story: https://adventofcode.com/2021/day/1
// Problem: Count increases in depth readings.
// Approach: Compare adjacent values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let nums: Vec<i64> = text.lines().filter(|l| !l.is_empty()).map(|l| l.parse().unwrap()).collect();
    let count = nums.windows(2).filter(|w| w[1] > w[0]).count();
    println!("{count}");
}
