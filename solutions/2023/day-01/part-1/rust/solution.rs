// 2023 Day 1 Part 1: Trebuchet?!
// Original story: https://adventofcode.com/2023/day/1
// Problem: Sum two-digit calibration values from first and last numeric digit.
// Approach: Extract digits per line and combine endpoints.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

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
