// 2015 Day 15 Part 1: Science for Hungry People
// Original story: https://adventofcode.com/2015/day/15
// Problem: Optimize cookie score using 100 teaspoons.
// Approach: Enumerate integer compositions of 100; clamp four property totals to zero then multiply.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

constexpr bool exact_calories = 1 == 2;
using Properties = std::array<long long, 5>;

long long best(const std::vector<Properties>& rows, size_t i, int left, Properties totals) {
    const auto& row = rows[i];
    if (i + 1 == rows.size()) {
        for (int j = 0; j < 5; ++j) totals[j] += left * row[j];
        if (exact_calories && totals[4] != 500) return 0;
        long long score = 1;
        for (int j = 0; j < 4; ++j) score *= std::max(0LL, totals[j]);
        return score;
    }
    long long result = 0;
    for (int amount = 0; amount <= left; ++amount) {
        result = std::max(result, best(rows, i + 1, left - amount, totals));
        for (int j = 0; j < 5; ++j) totals[j] += row[j];
    }
    return result;
}

int main() {
    std::ifstream input("input.txt");
    std::vector<Properties> ingredients;
    std::string line;
    const std::regex number(R"(-?\d+)");
    while (std::getline(input, line)) {
        const auto colon = line.find(':');
        if (colon == std::string::npos) continue;
        const auto attributes = line.substr(colon + 1);
        auto it = std::sregex_iterator(attributes.begin(), attributes.end(), number);
        Properties row{};
        for (auto& n : row) {
            if (it == std::sregex_iterator()) return 1;
            n = std::stoll((it++)->str());
        }
        ingredients.push_back(row);
    }
    if (ingredients.empty()) return 1;
    std::cout << best(ingredients, 0, 100, {}) << '\n';
}
