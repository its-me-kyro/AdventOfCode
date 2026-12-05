// 2015 Day 18 Part 1: Like a GIF For Your Yard
// Original story: https://adventofcode.com/2015/day/18
// Problem: Simulate lights for 100 steps.
// Approach: Apply eight-neighbor cellular automaton rules synchronously.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    const int steps = argc == 3 && std::string(argv[1]) == "--steps" ? std::stoi(argv[2]) : 100;
    std::ifstream input("input.txt");
    std::vector<std::string> grid;
    for (std::string line; input >> line;) grid.push_back(line);
    if (grid.empty()) return 1;
    const int height = grid.size(), width = grid.front().size();
    auto enforce = [&](auto& board) {
        if (1 == 2) {
            board.front().front() = board.front().back() = '#';
            board.back().front() = board.back().back() = '#';
        }
    };
    enforce(grid);
    auto next = grid;
    for (int i = 0; i < steps; ++i) {
        for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) {
            int count = 0;
            for (int ny = std::max(0, y - 1); ny < std::min(height, y + 2); ++ny)
                for (int nx = std::max(0, x - 1); nx < std::min(width, x + 2); ++nx)
                    if ((ny != y || nx != x) && grid[ny][nx] == '#') ++count;
            next[y][x] = (count == 3 || (grid[y][x] == '#' && count == 2)) ? '#' : '.';
        }
        enforce(next);
        next.swap(grid);
    }
    long long result = 0;
    for (const auto& row : grid) result += std::count(row.begin(), row.end(), '#');
    std::cout << result << '\n';
}
