// 2017 Day 6 Part 1: Memory Reallocation
// Original story: https://adventofcode.com/2017/day/6
// Problem: Count redistributions before a bank configuration repeats.
// Approach: Track tuple states; redistribute max bank to following positions with lowest-index tie break.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>
int main() {
    std::ifstream input("input.txt");
    std::vector<long long> banks;
    for (long long b; input >> b;) {
        if (b < 0) throw std::invalid_argument("Negative bank");
        banks.push_back(b);
    }
    if (banks.empty()) throw std::invalid_argument("No banks");
    std::map<std::vector<long long>, long long> seen;
    const auto n = static_cast<long long>(banks.size());
    long long step = 0;
    while (!seen.count(banks)) {
        seen.emplace(banks, step++);
        long long i = 0;
        for (long long j = 1; j < n; ++j) if (banks[j] > banks[i]) i = j;
        const auto blocks = banks[i];
        banks[i] = 0;
        for (auto& b : banks) b += blocks / n;
        for (long long j = 1; j <= blocks % n; ++j) ++banks[(i + j) % n];
    }
    std::cout << (PART == 1 ? step : step - seen.at(banks)) << '\n';
}
