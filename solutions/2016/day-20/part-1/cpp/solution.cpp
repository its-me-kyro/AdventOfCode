// 2016 Day 20 Part 1: Firewall Rules
// Original story: https://adventofcode.com/2016/day/20
// Problem: Find lowest IP not covered by blocked intervals.
// Approach: Sort and merge overlapping/adjacent ranges, then find first gap.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
int main(int argc, char** argv) {
    constexpr std::uint64_t max_address = 4294967295ULL;
    std::uint64_t limit = max_address;
    if (argc != 1) {
        if (argc != 3 || std::string(argv[1]) != "--max") throw std::runtime_error("Expected --max N");
        const std::string value(argv[2]);
        if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos)
            throw std::runtime_error("Invalid address limit");
        limit = std::stoull(value);
        if (limit > max_address) throw std::runtime_error("Invalid address limit");
    }
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Cannot open input.txt");
    std::vector<std::pair<std::uint64_t, std::uint64_t>> ranges;
    const std::regex interval(R"(^\s*([0-9]+)\s*-\s*([0-9]+)\s*$)");
    for (std::string line; std::getline(input, line);) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        std::smatch match;
        if (!std::regex_match(line, match, interval)) throw std::runtime_error("Invalid interval");
        const std::uint64_t lo = std::stoull(match[1].str()), hi = std::stoull(match[2].str());
        if (lo > hi || hi > max_address) throw std::runtime_error("Reversed or out-of-domain interval");
        if (lo <= limit) ranges.emplace_back(lo, std::min(hi, limit));
    }
    std::sort(ranges.begin(), ranges.end());
    std::uint64_t cursor = 0, missing = 0;
    for (const auto& [lo, hi] : ranges) {
        if (cursor < lo) {
            if (1 == 1) {
                std::cout << cursor << '\n';
                return 0;
            }
            missing += lo - cursor;
        }
        cursor = std::max(cursor, hi + 1);
    }
    if (1 == 1) {
        if (cursor > limit) throw std::runtime_error("No allowed address");
        std::cout << cursor << '\n';
    } else std::cout << missing + limit + 1 - cursor << '\n';
}
