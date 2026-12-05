// 2017 Day 5 Part 1: A Maze of Twisty Trampolines, All Alike
// Original story: https://adventofcode.com/2017/day/5
// Problem: Count jumps before exiting offset array.
// Approach: Read offset, increment its cell, then jump by old value.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <fstream>
#include <iostream>
#include <vector>
int main() {
    std::ifstream input("input.txt");
    std::vector<long long> offsets;
    for (long long n; input >> n;) offsets.push_back(n);
    long long pos = 0, steps = 0;
    while (pos >= 0 && pos < static_cast<long long>(offsets.size())) {
        const long long offset = offsets[pos];
        offsets[pos] += PART == 2 && offset >= 3 ? -1 : 1;
        pos += offset;
        ++steps;
    }
    std::cout << steps << '\n';
}
