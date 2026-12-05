// 2019 Day 1 Part 2: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Include fuel's own fuel.
// Approach: Repeat formula until nonpositive and accumulate positive values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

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
