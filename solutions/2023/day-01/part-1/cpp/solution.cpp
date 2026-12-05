// 2023 Day 1 Part 1: Trebuchet?!
// Original story: https://adventofcode.com/2023/day/1
// Problem: Sum two-digit calibration values from first and last numeric digit.
// Approach: Extract digits per line and combine endpoints.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::string line;
    long long total = 0;
    while (std::getline(in, line)) {
        char first = 0, last = 0;
        for (char c : line) if (c >= '0' && c <= '9') { if (!first) first = c; last = c; }
        if (first) total += (first - '0') * 10 + (last - '0');
    }
    std::cout << total << "\n";
}
