// 2015 Day 9 Part 1: All in a Single Night
// Original story: https://adventofcode.com/2015/day/9
// Problem: Find shortest route visiting every location exactly once.
// Approach: Enumerate permutations or use subset DP keyed by visited set and last city.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

int main() {
    constexpr int part = 1;
    using Mask = std::uint64_t;
    using Length = unsigned long long;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    std::unordered_map<std::string, std::size_t> ids;
    std::vector<std::tuple<std::size_t, std::size_t, Length>> edges;
    auto id = [&](const std::string& name) { return ids.emplace(name, ids.size()).first->second; };
    for (std::string line; std::getline(input, line);) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        std::istringstream words(line);
        std::string left, to, right, equal, extra;
        Length distance;
        if (!(words >> left >> to >> right >> equal >> distance) || to != "to" || equal != "=" || (words >> extra))
            throw std::runtime_error("Invalid route");
        const auto a = id(left), b = id(right);
        edges.emplace_back(a, b, distance);
    }
    const auto n = ids.size();
    if (n > 63) throw std::runtime_error("More than 63 cities cannot fit into the subset mask");
    std::vector<std::unordered_map<std::size_t, Length>> graph(n);
    for (const auto& [a, b, cost] : edges) {
        graph[a][b] = cost;
        graph[b][a] = cost;
    }
    auto better = [](Length a, Length b) { return part == 1 ? a < b : a > b; };
    std::vector<std::unordered_map<Mask, Length>> states(n);
    for (std::size_t city = 0; city < n; ++city) states[city][Mask{1} << city] = 0;
    for (std::size_t depth = 1; depth < n; ++depth) {
        std::vector<std::unordered_map<Mask, Length>> next(n);
        for (std::size_t city = 0; city < n; ++city) {
            for (const auto& [seen, distance] : states[city]) {
                for (const auto& [other, edge] : graph[city]) {
                    const Mask bit = Mask{1} << other;
                    if (seen & bit) continue;
                    const Length candidate = distance + edge;
                    auto [it, inserted] = next[other].emplace(seen | bit, candidate);
                    if (!inserted && better(candidate, it->second)) it->second = candidate;
                }
            }
        }
        states.swap(next);
    }
    std::optional<Length> answer;
    for (const auto& by_mask : states)
        for (const auto& entry : by_mask)
            if (!answer || better(entry.second, *answer)) answer = entry.second;
    if (!answer) throw std::runtime_error("No route visits every city exactly once");
    std::cout << *answer << '\n';
}
