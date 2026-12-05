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
