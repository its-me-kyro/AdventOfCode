// 2015 Day 6 Part 2: Probably a Fire Hazard
// Original story: https://adventofcode.com/2015/day/6
// Problem: Sum brightness under increment/decrement/toggle rules.
// Approach: Use integer cells, clamp off to zero, and add two for toggle.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    constexpr int part = 2;
    constexpr int size = 1000;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    std::vector<unsigned> grid(size * size);
    const std::regex command(R"(\s*(turn on|turn off|toggle) (\d+),(\d+) through (\d+),(\d+)\s*)");
    for (std::string line; std::getline(input, line);) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        std::smatch match;
        if (!std::regex_match(line, match, command)) throw std::runtime_error("Invalid light command");
        const std::string action = match[1];
        int x1 = std::stoi(match[2]), y1 = std::stoi(match[3]);
        int x2 = std::stoi(match[4]), y2 = std::stoi(match[5]);
        if (x1 > x2) std::swap(x1, x2);
        if (y1 > y2) std::swap(y1, y2);
        if (x2 >= size || y2 >= size) throw std::runtime_error("Light coordinate is outside the grid");
        for (int y = y1; y <= y2; ++y) {
            const int start = y * size + x1, end = y * size + x2 + 1;
            if constexpr (part == 1) {
                if (action != "toggle") {
                    std::fill(grid.begin() + start, grid.begin() + end, action == "turn on");
                    continue;
                }
            }
            for (int i = start; i < end; ++i) {
                if constexpr (part == 1) grid[i] ^= 1;
                else if (action == "turn off") {
                    if (grid[i]) --grid[i];
                } else grid[i] += action == "toggle" ? 2 : 1;
            }
        }
    }
    std::cout << std::accumulate(grid.begin(), grid.end(), 0ULL) << '\n';
}
