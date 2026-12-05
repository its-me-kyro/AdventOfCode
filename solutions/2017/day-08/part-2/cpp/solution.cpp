// 2017 Day 8 Part 2: I Heard You Like Registers
// Original story: https://adventofcode.com/2017/day/8
// Problem: Find greatest register value ever held.
// Approach: Track running maximum during execution.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
bool compare(long long a, const std::string& p, long long b) {
    if (p == "<") return a < b;
    if (p == ">") return a > b;
    if (p == "<=") return a <= b;
    if (p == ">=") return a >= b;
    if (p == "==") return a == b;
    if (p == "!=") return a != b;
    throw std::runtime_error("Unknown predicate");
}
int main() {
    std::ifstream input("input.txt");
    std::map<std::string, long long> registers;
    std::string target, action, ignored, check, predicate;
    long long amount, value, peak = 0;
    while (input >> target >> action >> amount >> ignored >> check >> predicate >> value) {
        auto& entry = registers[target];
        if (compare(registers[check], predicate, value)) {
            entry += action == "inc" ? amount : -amount;
            if (entry > peak) peak = entry;
        }
    }
    long long final = registers.empty() ? 0 : registers.begin()->second;
    for (const auto& kv : registers) if (kv.second > final) final = kv.second;
    std::cout << (PART == 1 ? final : peak) << '\n';
}
