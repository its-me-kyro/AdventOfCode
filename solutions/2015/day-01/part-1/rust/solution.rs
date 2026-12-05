// 2015 Day 1 Part 1: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Compute Santa's final floor from parentheses.
// Approach: Sum +1 for opening and -1 for closing.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

use std::fs;
fn main() {
    let data = fs::read_to_string("input.txt").expect("input.txt");
    let floor = data.chars().fold(0, |acc, c| acc + if c == '(' { 1 } else if c == ')' { -1 } else { 0 });
    println!("{floor}");
}
