// 2017 Day 4 Part 2: High-Entropy Passphrases
// Original story: https://adventofcode.com/2017/day/4
// Problem: Reject anagram duplicates.
// Approach: Canonicalize each word by sorted letters before set comparison.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
int main() {
    std::ifstream input("input.txt");
    std::string line, word;
    long long valid = 0;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        std::set<std::string> seen;
        bool duplicate = false;
        while (row >> word) {
            if (PART == 2) std::sort(word.begin(), word.end());
            if (!seen.insert(word).second) duplicate = true;
        }
        if (!seen.empty() && !duplicate) ++valid;
    }
    std::cout << valid << '\n';
}
