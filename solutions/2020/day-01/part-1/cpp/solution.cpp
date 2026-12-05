// 2020 Day 1 Part 1: Report Repair
// Original story: https://adventofcode.com/2020/day/1
// Problem: Find two entries totaling 2020 and multiply.
// Approach: Scan values using complement hash set.
// Provenance: Corrected implementation; original retained in source-original
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <unordered_set>
int main() {
    std::ifstream in("input.txt");
    std::unordered_set<long long> seen;
    long long n;
    while (in >> n) {
        if (seen.count(2020-n)) { std::cout << n*(2020-n) << "\n"; return 0; }
        seen.insert(n);
    }
}
