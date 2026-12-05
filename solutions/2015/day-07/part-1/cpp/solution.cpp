// 2015 Day 7 Part 1: Some Assembly Required
// Original story: https://adventofcode.com/2015/day/7
// Problem: Evaluate wire a in a circuit of bitwise gates.
// Approach: Parse dependency expressions and memoize recursive 16-bit evaluation.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cctype>
#include <fstream>
#include <functional>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

constexpr unsigned mask = 0xffff;

int main() {
    constexpr int part = 1;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    std::unordered_map<std::string, std::vector<std::string>> circuit;
    for (std::string line; std::getline(input, line);) {
        std::istringstream words(line);
        std::vector<std::string> expression;
        std::string word;
        while (words >> word && word != "->") expression.push_back(word);
        if (expression.empty()) continue;
        if (word != "->" || !(words >> word)) throw std::runtime_error("Invalid circuit line");
        circuit.emplace(word, expression);
    }
    auto evaluate_a = [&](std::optional<unsigned> override) {
        std::unordered_map<std::string, unsigned> memo;
        std::unordered_set<std::string> visiting;
        std::function<unsigned(const std::string&)> signal = [&](const std::string& token) -> unsigned {
            if (!token.empty() && std::all_of(token.begin(), token.end(), [](unsigned char c) { return std::isdigit(c); })) {
                unsigned val = 0;
                for (char c : token) val = (val * 10 + (c - '0')) & mask;
                return val;
            }
            if (token == "b" && override.has_value()) return *override;
            if (const auto match = memo.find(token); match != memo.end()) return match->second;
            if (!visiting.insert(token).second) throw std::runtime_error("Circuit dependency cycle");
            const auto& fields = circuit.at(token);
            unsigned value = 0;
            if (fields.size() == 1) value = signal(fields[0]);
            else if (fields.size() == 2 && fields[0] == "NOT") value = ~signal(fields[1]);
            else if (fields.size() == 3) {
                const auto a = signal(fields[0]), b = signal(fields[2]);
                if (fields[1] == "AND") value = a & b;
                else if (fields[1] == "OR") value = a | b;
                else if (fields[1] == "LSHIFT") value = b < 16 ? a << b : 0;
                else if (fields[1] == "RSHIFT") value = b < 16 ? a >> b : 0;
                else throw std::runtime_error("Unknown gate");
            } else throw std::runtime_error("Invalid circuit expression");
            visiting.erase(token);
            return memo[token] = value & mask;
        };
        return signal("a");
    };
    const unsigned initial = evaluate_a(std::nullopt);
    std::cout << (part == 1 ? initial : evaluate_a(initial)) << '\n';
}
