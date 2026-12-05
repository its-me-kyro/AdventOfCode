// 2024 Day 1 Part 2: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Calculate similarity score.
// Approach: Count right-column frequencies and sum each left value times its frequency.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> left;
    std::unordered_map<long long, long long> counts;
    long long a, b;
    while (in >> a >> b) { left.push_back(a); counts[b]++; }
    long long total = 0;
    for (long long n : left) total += n * counts[n];
    std::cout << total << "\n";
}
