// 2026 Day 6 Part 2: Obscured Airfield
// Original story: https://adventofcode.com/2026/day/6
// Problem: Use the known positions of lights 1, 2 and 3 to find the coordinates of light 2026.
// Approach: Use distances from two neighboring corners to assign local grid coordinates. Test the eight orientations and translate to match the known positions.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.7

#include <cmath>
#include <fstream>
#include <set>
#include <tuple>
#include <utility>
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

using Graph = std::unordered_map<std::string, std::unordered_set<std::string>>;
using Distances = std::unordered_map<std::string, int>;
using Point = std::pair<long long, long long>;
using Anchor = std::pair<std::string, Point>;

Graph parse(std::istream& input) {
    Graph graph;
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

    return graph;
}

Distances distances(const Graph& graph, const std::string& start) {
    Distances result{{start, 0}};
    std::vector<std::string> queue{start};
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const auto node = queue[i];
        const int next = result.at(node) + 1;
        for (const auto& neighbor : graph.at(node)) {
            if (result.emplace(neighbor, next).second) queue.push_back(neighbor);
        }
    }
    return result;
}

Point solve(std::istream& input, const std::string& target, const std::vector<Anchor>& anchors) {
    const auto graph = parse(input);
    const auto side = static_cast<long long>(std::sqrt(static_cast<double>(graph.size())));
    std::vector<std::string> corners;
    for (const auto& [node, neighbors] : graph) {
        if (neighbors.size() == 2) corners.push_back(node);
    }
    if (static_cast<std::size_t>(side * side) != graph.size() || corners.size() != 4) {
        throw std::runtime_error("Expected a square grid with four corners");
    }
    const auto steps = side - 1;
    const auto first = distances(graph, corners.front());
    if (first.size() != graph.size()) throw std::runtime_error("The grid is disconnected");
    std::string adjacent;
    for (const auto& node : corners) {
        if (first.at(node) == steps) {
            adjacent = node;
            break;
        }
    }
    if (adjacent.empty()) throw std::runtime_error("No adjacent corner found");
    const auto second = distances(graph, adjacent);
    auto relative = [&](const std::string& node) -> Point {
        const auto numerator = first.at(node) - second.at(node) + steps;
        const auto x = numerator / 2;
        const auto y = first.at(node) - x;
        if (numerator % 2 != 0 || x < 0 || y < 0 || x > steps || y > steps) {
            throw std::runtime_error("Distance pair does not fit a square grid");
        }
        return {x, y};
    };

    const auto [ox, oy] = relative(anchors.at(0).first);
    const auto [rx, ry] = anchors.at(0).second;
    const auto point = relative(target);
    std::vector<std::pair<Point, Point>> diffs;
    for (std::size_t i = 1; i < anchors.size(); ++i) {
        diffs.emplace_back(relative(anchors[i].first), anchors[i].second);
    }
    std::set<Point> results;
    for (bool swap : {false, true}) for (int sx : {-1, 1}) for (int sy : {-1, 1}) {
        auto locate = [&](Point local) -> Point {
            auto dx = local.first - ox;
            auto dy = local.second - oy;
            if (swap) std::swap(dx, dy);
            return {rx + sx * dx, ry + sy * dy};
        };
        bool fits = true;
        for (const auto& [local, actual] : diffs) {
            if (locate(local) != actual) fits = false;
        }
        if (fits) results.insert(locate(point));
    }
    if (results.size() != 1) {
        throw std::runtime_error("The given anchors do not locate the target uniquely");
    }
    return *results.begin();
}

int main(int argc, char** argv) {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Cannot open input.txt");
    std::string target = argc > 1 ? argv[1] : "2026";
    std::vector<Anchor> anchors{{"1", {47, 30}}, {"2", {29, 59}}, {"3", {56, 35}}};
    if (argc > 2) {
        anchors.clear();
        for (int i = 2; i < argc; ++i) {
            std::istringstream fields(argv[i]);
            std::string node, x, y;
            std::getline(fields, node, ':');
            std::getline(fields, x, ':');
            std::getline(fields, y, ':');
            anchors.push_back({node, {std::stoll(x), std::stoll(y)}});
        }
    }
    const auto [x, y] = solve(input, target, anchors);
    std::cout << x << ',' << y << '\n';
}
