// 2016 Day 21 Part 2: Scrambled Letters and Hash
// Original story: https://adventofcode.com/2016/day/21
// Problem: Recover original password from scrambled result.
// Approach: Reverse instructions; invert each operation, enumerate rotations for position-based rotate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
struct Op { std::string type, x, y; };

Op parse(const std::string& line) {
    static const std::vector<std::pair<std::string, std::regex>> patterns = {
        {"swap", std::regex(R"(^swap position ([0-9]+) with position ([0-9]+)$)")},
        {"letter", std::regex(R"(^swap letter ([a-z]) with letter ([a-z])$)")},
        {"rotate", std::regex(R"(^rotate (left|right) ([0-9]+) steps?$)")},
        {"based", std::regex(R"(^rotate based on position of letter ([a-z])$)")},
        {"reverse", std::regex(R"(^reverse positions ([0-9]+) through ([0-9]+)$)")},
        {"move", std::regex(R"(^move position ([0-9]+) to position ([0-9]+)$)")},
    };
    for (const auto& [op, pattern] : patterns) {
        std::smatch m;
        if (std::regex_match(line, m, pattern))
            return Op{op, m[1].str(), m.size() > 2 ? m[2].str() : ""};
    }
    throw std::runtime_error("Unknown operation: " + line);
}
std::string rotate(const std::string& s, std::size_t steps) {
    steps %= s.size();
    return s.substr(s.size() - steps) + s.substr(0, s.size() - steps);
}
std::string apply_op(std::string s, const Op& op, bool reverse = false) {
    if (op.type == "based") {
        const std::size_t i = s.find(op.x);
        if (i == std::string::npos) throw std::runtime_error("Letter absent from string");
        return rotate(s, 1 + i + (i >= 4));
    }
    if (op.type == "rotate") {
        std::size_t steps = 0;
        for (char digit : op.y) steps = (10 * steps + (digit - '0')) % s.size();
        return rotate(s, ((op.x == "right") != reverse) ? steps : s.size() - steps);
    }
    std::size_t a = op.type == "letter" ? s.find(op.x) : std::stoull(op.x);
    std::size_t b = op.type == "letter" ? s.find(op.y) : std::stoull(op.y);
    if (a >= s.size() || b >= s.size()) throw std::runtime_error("Position outside string");
    if (op.type == "swap" || op.type == "letter") std::swap(s[a], s[b]);
    else if (op.type == "reverse") {
        if (a > b) throw std::runtime_error("Reversed interval");
        std::reverse(s.begin() + a, s.begin() + b + 1);
    } else if (op.type == "move") {
        if (reverse) std::swap(a, b);
        const char c = s[a];
        s.erase(a, 1);
        s.insert(b, 1, c);
    }
    return s;
}
int main(int argc, char** argv) {
    if (argc != 1 && (argc != 3 || std::string(argv[1]) != "--target"))
        throw std::runtime_error("Expected --target VALUE");
    std::string start = argc == 1 ? "fbgdceah" : argv[2];
    if (start.empty() || start.find_first_not_of("abcdefghijklmnopqrstuvwxyz") != std::string::npos ||
        std::set<char>(start.begin(), start.end()).size() != start.size())
        throw std::runtime_error("Expected distinct lowercase letters");
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Cannot open input.txt");
    std::vector<Op> ops;
    for (std::string line; std::getline(input, line);) {
        const auto first = line.find_first_not_of(" \t\r");
        if (first == std::string::npos) continue;
        ops.push_back(parse(line.substr(first, line.find_last_not_of(" \t\r") - first + 1)));
    }
    if (2 == 1) {
        for (const auto& op : ops) start = apply_op(start, op);
        std::cout << start << '\n';
    } else {
        std::set<std::string> candidates{start};
        for (auto it = ops.rbegin(); it != ops.rend(); ++it) {
            std::set<std::string> parents;
            for (const auto& s : candidates) {
                if (it->type == "based") {
                    for (std::size_t k = 0; k < s.size(); ++k) {
                        const auto t = rotate(s, k);
                        if (apply_op(t, *it) == s) parents.insert(t);
                    }
                } else parents.insert(apply_op(s, *it, true));
            }
            candidates = std::move(parents);
        }
        if (candidates.size() != 1)
            throw std::runtime_error("Expected one preimage, found " + std::to_string(candidates.size()));
        std::cout << *candidates.begin() << '\n';
    }
}
