// 2015 Day 16 Part 2: Aunt Sue
// Original story: https://adventofcode.com/2015/day/16
// Problem: Use greater-than for cats/trees and less-than for pomeranians/goldfish.
// Approach: Apply attribute-specific predicates.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <string>

const std::map<std::string, int> target{{"children", 3}, {"cats", 7}, {"samoyeds", 2},
    {"pomeranians", 3}, {"akitas", 0}, {"vizslas", 0}, {"goldfish", 5}, {"trees", 3},
    {"cars", 2}, {"perfumes", 1}};

bool matches(const std::string& name, int amount) {
    const int expected = target.at(name);
    if (2 == 2) {
        if (name == "cats" || name == "trees") return amount > expected;
        if (name == "pomeranians" || name == "goldfish") return amount < expected;
    }
    return amount == expected;
}

int main() {
    std::ifstream input("input.txt");
    const std::regex heading(R"(^Sue\s+(\d+):\s*(.*)$)"), reading(R"((\w+):\s*(\d+))");
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::smatch match;
        if (!std::regex_match(line, match, heading)) continue;
        const std::string fields = match[2];
        bool valid = true;
        for (auto it = std::sregex_iterator(fields.begin(), fields.end(), reading); it != std::sregex_iterator(); ++it)
            if (!matches((*it)[1], std::stoi((*it)[2]))) { valid = false; break; }
        if (valid) { std::cout << match[1] << '\n'; return 0; }
    }
    std::cerr << "No candidate matches the readings\n";
    return 1;
}
