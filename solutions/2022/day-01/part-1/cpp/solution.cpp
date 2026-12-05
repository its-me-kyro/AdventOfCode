// 2022 Day 1 Part 1: Calorie Counting
// Original story: https://adventofcode.com/2022/day/1
// Problem: Find highest elf calorie total.
// Approach: Split groups at blank lines and sum each.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::stringstream buf; buf << in.rdbuf();
    std::string text = buf.str();
    long long best = 0, cur = 0;
    std::string line;
    std::istringstream ss(text);
    while (std::getline(ss, line)) {
        if (line.empty()) { best = std::max(best, cur); cur = 0; }
        else cur += std::stoll(line);
    }
    best = std::max(best, cur);
    std::cout << best << "\n";
}
