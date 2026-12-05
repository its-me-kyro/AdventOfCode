// 2024 Day 25 Part 1: Code Chronicle
// Original story: https://adventofcode.com/2024/day/25
// Problem: Count compatible lock/key profiles.
// Approach: Convert schematics to column heights and count pairs whose sums fit interior height.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("input.txt not found");
    std::vector<std::vector<int>> locks, keys;
    std::vector<std::string> rows;
    std::size_t width = 0, height = 0;
    const auto process = [&]() {
        if (rows.empty()) return;
        const std::size_t h = rows.size(), w = rows.front().size();
        if (h < 3 || w == 0) throw std::runtime_error("invalid schematic");
        if (height && (h != height || w != width)) throw std::runtime_error("schematic sizes must match");
        height = h;
        width = w;
        for (const auto& r : rows) if (r.size() != w || r.find_first_not_of(".#") != std::string::npos)
            throw std::runtime_error("invalid schematic");
        const std::string blank(w, '.'), filled(w, '#');
        const bool lock = rows.front() == filled && rows.back() == blank;
        const bool key = rows.front() == blank && rows.back() == filled;
        if (!lock && !key) throw std::runtime_error("expected filled and empty edges");
        std::vector<int> profile(w, -1);
        for (std::size_t x = 0; x < w; ++x) {
            bool opened = false;
            for (std::size_t y = 0; y < h; ++y) {
                const char c = rows[lock ? y : h - 1 - y][x];
                if (c == '.') opened = true;
                else {
                    if (opened) throw std::runtime_error("schematic pin is not contiguous");
                    ++profile[x];
                }
            }
        }
        (lock ? locks : keys).push_back(profile);
        rows.clear();
    };
    std::string line;
    while (std::getline(input, line)) {
        const auto first = line.find_first_not_of("\r\t ");
        const auto last = line.find_last_not_of("\r\t ");
        if (first == std::string::npos) process();
        else rows.push_back(line.substr(first, last-first+1));
    }
    process();
    unsigned long long count = 0;
    if (height >= 3) {
        for (const auto& l : locks) for (const auto& k : keys) {
            bool fits = true;
            for (std::size_t x = 0; x < width; ++x)
                if (static_cast<std::size_t>(l[x] + k[x]) > height - 2) { fits = false; break; }
            if (fits) ++count;
        }
    }
    std::cout << count << '\n';
}
