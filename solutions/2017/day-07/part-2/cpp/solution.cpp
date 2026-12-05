// 2017 Day 7 Part 2: Recursive Circus
// Original story: https://adventofcode.com/2017/day/7
// Problem: Find corrected weight of unbalanced node.
// Approach: Postorder subtree sums; descend into odd-weight child and adjust its own weight.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
struct Node { long long weight = 0, total = 0; std::vector<std::string> children; int bad = 0; };
int main() {
    std::ifstream input("input.txt");
    const std::regex format(R"(\s*(\w+)\s+\((\d+)\)(?:\s*->\s*(.*?))?\s*)");
    std::map<std::string, Node> nodes;
    std::set<std::string> children;
    for (std::string line; std::getline(input, line);) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        std::smatch m;
        if (!std::regex_match(line, m, format) || nodes.count(m[1])) throw std::runtime_error("Invalid or repeated node");
        auto& n = nodes[m[1]];
        n.weight = std::stoll(m[2]);
        std::string childpart = m[3];
        for (char& c : childpart) if (c == ',') c = ' ';
        std::istringstream row(childpart);
        for (std::string child; row >> child;) {
            if (!children.insert(child).second) throw std::runtime_error("Two parents");
            n.children.push_back(child);
        }
    }
    std::vector<std::string> order;
    for (const auto& kv : nodes) if (!children.count(kv.first)) order.push_back(kv.first);
    if (order.size() != 1) throw std::runtime_error("Expected one root");
    std::set<std::string> visited{order[0]};
    for (std::size_t i = 0; i < order.size(); ++i) for (const auto& child : nodes.at(order[i]).children) {
        if (!nodes.count(child) || !visited.insert(child).second) throw std::runtime_error("Invalid tree");
        order.push_back(child);
    }
    if (visited.size() != nodes.size()) throw std::runtime_error("Disconnected tree");
    if (PART == 1) { std::cout << order[0] << '\n'; return 0; }
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        auto& n = nodes.at(*it);
        n.total = n.weight;
        std::set<long long> sums;
        for (const auto& child : n.children) {
            const auto& ch = nodes.at(child);
            n.total += ch.total;
            n.bad += ch.bad;
            sums.insert(ch.total);
        }
        n.bad += sums.size() > 1;
    }
    // Descending into a candidate branch must preserve every sibling balance.
    std::vector<std::pair<std::string, std::optional<long long>>> agenda{{order[0], std::nullopt}};
    std::vector<long long> solutions;
    while (!agenda.empty()) {
        auto [name, needed] = agenda.back();
        agenda.pop_back();
        const auto& n = nodes.at(name);
        if (needed && *needed != 0 && n.bad == 0 && n.weight + *needed >= 0) solutions.push_back(n.weight + *needed);
        std::map<long long, int> sums;
        int bad_children = 0;
        for (const auto& c : n.children) {
            const auto& ch = nodes.at(c);
            ++sums[ch.total];
            bad_children += ch.bad;
        }
        for (const auto& c : n.children) {
            const auto& ch = nodes.at(c);
            if (ch.bad != bad_children) continue;
            if (n.children.size() == 1) { agenda.emplace_back(c, needed); continue; }
            if (sums.size() > 2 || (sums.size() == 2 && sums.at(ch.total) != 1)) continue;
            long long delta = 0;
            for (const auto& kv : sums) if (kv.first != ch.total) delta = kv.first - ch.total;
            if (delta != 0 && (!needed || *needed == delta)) agenda.emplace_back(c, delta);
        }
    }
    if (solutions.size() != 1) {
        std::cerr << "Expected one correction, found " << solutions.size() << '\n';
        return 1;
    }
    std::cout << solutions[0] << '\n';
}
