// 2026 Day 6 Part 1: Obscured Airfield
// Original story: https://adventofcode.com/2026/day/6
// Problem: Find the ID of the central light in a square grid described by wire connections.
// Approach: Find the four degree-two corners and use multi-source breadth-first search. The center is the only vertex farthest from its nearest corner.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.8

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

std::string solve(std::istream& input) {
    std::unordered_map<std::string, std::unordered_set<std::string>> graph;
    for (std::string line; std::getline(input, line);) {
        if (trim(line).empty()) continue;
        const auto dash = line.find('-');
        if (dash == std::string::npos) throw std::runtime_error("Expected a dash");
        const auto source = trim(line.substr(0, dash));
        graph.try_emplace(source);
        std::istringstream targets(line.substr(dash + 1));
        for (std::string field; std::getline(targets, field, ',');) {
            const auto target = trim(field);
            if (target.empty()) continue;
            graph[source].insert(target);
            graph[target].insert(source);
        }
    }

    if (graph.size() == 1) return graph.begin()->first;
    std::vector<std::string> queue;
    std::unordered_map<std::string, int> distance;
    for (const auto& [node, neighbors] : graph) {
        if (neighbors.size() == 2) {
            queue.push_back(node);
            distance.emplace(node, 0);
        }
    }
    if (queue.size() != 4) throw std::runtime_error("Expected four corners of a square grid");
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const auto node = queue[i];
        const int next = distance.at(node) + 1;
        for (const auto& neighbor : graph.at(node)) {
            if (distance.emplace(neighbor, next).second) queue.push_back(neighbor);
        }
    }
    if (queue.size() != graph.size()) throw std::runtime_error("The grid is disconnected");
    if (distance.at(queue.back()) == distance.at(queue[queue.size() - 2])) {
        throw std::runtime_error("The grid does not have a unique center");
    }
    return queue.back();
}

int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Cannot open input.txt");
    std::cout << solve(input) << '\n';
}
