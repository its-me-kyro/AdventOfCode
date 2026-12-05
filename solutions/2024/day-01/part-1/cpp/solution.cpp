// 2024 Day 1 Part 1: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Sum distances between sorted location lists.
// Approach: Sort each column and sum paired absolute differences.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> left, right;
    long long a, b;
    while (in >> a >> b) { left.push_back(a); right.push_back(b); }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());
    long long total = 0;
    for (size_t i = 0; i < left.size(); ++i) total += std::llabs(left[i] - right[i]);
    std::cout << total << "\n";
}
