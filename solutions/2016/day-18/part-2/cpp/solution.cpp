// 2016 Day 18 Part 2: Like a Rogue
// Original story: https://adventofcode.com/2016/day/18
// Problem: Count safe tiles across 400000 rows.
// Approach: Use integer bitsets and XOR shifted rows or rolling arrays.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
int main(int argc, char** argv) {
    std::uint64_t rows = 400000;
    if (argc != 1) {
        if (argc != 3 || std::string(argv[1]) != "--rows") throw std::runtime_error("Expected --rows N");
        const std::string value(argv[2]);
        if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos)
            throw std::runtime_error("Invalid row count");
        rows = std::stoull(value);
    }
    std::ifstream input("input.txt");
    std::string line;
    input >> line;
    if (line.empty() || line.find_first_not_of(".^") != std::string::npos ||
        rows == 0 || rows > std::numeric_limits<std::uint64_t>::max() / line.size())
        throw std::runtime_error("Invalid tile row or row count");
    std::vector<unsigned char> prev(line.size() + 2), next(prev.size());
    for (std::size_t i = 0; i < line.size(); ++i) prev[i + 1] = line[i] == '^';
    std::uint64_t safe = 0;
    for (std::uint64_t y = 0; y < rows; ++y) {
        for (std::size_t i = 1; i <= line.size(); ++i) {
            safe += 1 - prev[i];
            next[i] = prev[i - 1] ^ prev[i + 1];
        }
        prev.swap(next);
    }
    std::cout << safe << '\n';
}
