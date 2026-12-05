// 2015 Day 5 Part 2: Doesn't He Have Intern-Elves For This?
// Original story: https://adventofcode.com/2015/day/5
// Problem: Count strings with a repeated nonoverlapping pair and a letter repeated with one gap.
// Approach: Track earliest pair indices and test s[i]==s[i+2].
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>

constexpr int part = 2;

bool is_nice(const std::string& text) {
    if constexpr (part == 1) {
        int vowels = 0;
        bool doubled = false;
        for (std::size_t i = 0; i < text.size(); ++i) {
            vowels += std::string("aeiou").find(text[i]) != std::string::npos;
            doubled |= i > 0 && text[i] == text[i - 1];
        }
        for (const std::string pair : {"ab", "cd", "pq", "xy"})
            if (text.find(pair) != std::string::npos) return false;
        return vowels >= 3 && doubled;
    }
    bool repeated = false, separated = false;
    std::unordered_map<std::string, std::size_t> first;
    for (std::size_t i = 0; i + 1 < text.size(); ++i) {
        auto it = first.emplace(text.substr(i, 2), i).first;
        repeated |= i - it->second >= 2;
        separated |= i + 2 < text.size() && text[i] == text[i + 2];
    }
    return repeated && separated;
}

int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    long long count = 0;
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        count += is_nice(line);
    }
    std::cout << count << '\n';
}
