// 2019 Day 1 Part 1: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Sum fuel per module mass.
// Approach: Compute floor(m/3)-2 for each mass.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

use std::fs;
fn main() {
    let text = fs::read_to_string("input.txt").expect("input.txt");
    let sum: i64 = text.lines().filter(|l| !l.is_empty()).map(|l| l.parse::<i64>().unwrap() / 3 - 2).sum();
    println!("{sum}");
}
