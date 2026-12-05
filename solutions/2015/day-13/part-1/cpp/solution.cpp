// 2015 Day 13 Part 1: Knights of the Dinner Table
// Original story: https://adventofcode.com/2015/day/13
// Problem: Maximize circular seating happiness.
// Approach: Combine directed edge weights and enumerate permutations fixing one guest.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::ifstream input("input.txt");
    std::map<std::string, int> ids;
    auto id = [&](const std::string& name) {
        const int next = static_cast<int>(ids.size());
        return ids.emplace(name, next).first->second;
    };
    struct Edge {int a, b, value;};
    std::vector<Edge> edges;
    for (std::string line; std::getline(input, line);) {
        std::istringstream row(line);
        std::string a, b, word, direction;
        int amount;
        if (!(row >> a >> word >> direction >> amount)) continue;
        while (row >> word) b = word;
        b.pop_back();
        edges.push_back({id(a), id(b), direction == "gain" ? amount : -amount});
    }
    int n = static_cast<int>(ids.size()) + false;
    if (!n) { std::cout << 0 << '\n'; return 0; }
    std::vector<std::vector<int>> weights(n, std::vector<int>(n));
    for (const auto& e : edges) {
        weights[e.a][e.b] += e.value;
        weights[e.b][e.a] += e.value;
    }
    std::vector<int> seats(n);
    std::iota(seats.begin(), seats.end(), 0);
    int best = std::numeric_limits<int>::min();
    do {
        int score = 0;
        for (int i = 0; i < n; ++i) score += weights[seats[i]][seats[(i+1)%n]];
        best = std::max(best, score);
    } while (std::next_permutation(seats.begin()+1, seats.end()));
    std::cout << best << '\n';
}
