// 2015 Day 1 Part 2: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Find the first basement entry.
// Approach: Scan prefix sums; return the first 1-based index with value -1.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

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
