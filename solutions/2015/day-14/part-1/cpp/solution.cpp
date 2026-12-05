// 2015 Day 14 Part 1: Reindeer Olympics
// Original story: https://adventofcode.com/2015/day/14
// Problem: Find maximum distance after 2503 seconds.
// Approach: Compute full fly/rest cycles plus remaining flying seconds.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

struct Runner {
    long long speed, flight, rest;
    long long distance(long long seconds) const {
        auto cycle = flight + rest;
        return speed * ((seconds / cycle) * flight + std::min(flight, seconds % cycle));
    }
};

int main(int argc, char** argv) {
    const long long duration = argc == 3 && std::string(argv[1]) == "--seconds" ? std::stoll(argv[2]) : 2503;
    std::ifstream input("input.txt");
    std::vector<Runner> runners;
    const std::regex number("[0-9]+");
    for (std::string line; std::getline(input, line);) {
        std::vector<long long> values;
        for (auto it = std::sregex_iterator(line.begin(), line.end(), number); it != std::sregex_iterator(); ++it)
            values.push_back(std::stoll(it->str()));
        if (values.size() == 3) runners.push_back({values[0], values[1], values[2]});
    }
    long long result = 0;
    if (false) {
        std::vector<long long> points(runners.size()), distances(runners.size());
        for (long long t = 1; t <= duration; ++t) {
            for (std::size_t i = 0; i < runners.size(); ++i) distances[i] = runners[i].distance(t);
            auto lead = *std::max_element(distances.begin(), distances.end());
            for (std::size_t i = 0; i < runners.size(); ++i) if (distances[i] == lead) ++points[i];
        }
        result = *std::max_element(points.begin(), points.end());
    } else {
        for (const auto& runner : runners) result = std::max(result, runner.distance(duration));
    }
    std::cout << result << '\n';
}
