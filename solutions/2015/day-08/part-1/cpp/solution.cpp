// 2015 Day 8 Part 1: Matchsticks
// Original story: https://adventofcode.com/2015/day/8
// Problem: Compare literal length with decoded string length.
// Approach: Scan escapes for quotes, backslashes and hex bytes; subtract decoded length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    constexpr int part = 1;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    unsigned long long total = 0;
    for (std::string line; std::getline(input, line);) {
        const auto start = line.find_first_not_of(" \t\r");
        if (start == std::string::npos) continue;
        line = line.substr(start, line.find_last_not_of(" \t\r") - start + 1);
        if constexpr (part == 2) {
            total += 2;
            for (const char c : line) total += c == '"' || c == '\\';
        } else {
            std::size_t decoded = 0;
            for (std::size_t i = 1; i + 1 < line.size(); ++decoded) {
                if (line[i] != '\\') ++i;
                else i += line[i + 1] == 'x' ? 4 : 2;
            }
            total += line.size() - decoded;
        }
    }
    std::cout << total << '\n';
}
