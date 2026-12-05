// 2018 Day 4 Part 1: Repose Record
// Original story: https://adventofcode.com/2018/day/4
// Problem: Find sleepiest guard times most slept minute.
// Approach: Sort events and accumulate per-guard minute histograms.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
constexpr int PART = 1;
int main() {
    ifstream in("input.txt");
    vector<string> lines;
    for (string line; getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) lines.push_back(line);
    }
    sort(lines.begin(), lines.end());
    map<int,array<int,60>> histogram;
    int guard = 0, start = 0;
    for (const string& line : lines) {
        int minute = stoi(line.substr(15, 2));
        string event = line.substr(19);
        if (event.rfind("Guard #", 0) == 0) guard = stoi(event.substr(7));
        else if (event == "falls asleep") start = minute;
        else if (event == "wakes up") {
            auto& counters = histogram[guard];
            for (int m = start; m < minute; ++m) ++counters[m];
        } else throw runtime_error("Unrecognized entry");
    }
    int high = -1;
    long long answer = 0;
    for (const auto& [id, histogram] : histogram) {
        auto peak = max_element(histogram.begin(), histogram.end());
        int score = PART == 1 ? accumulate(histogram.begin(), histogram.end(), 0) : *peak;
        if (score > high) { high = score; answer = id * (peak - histogram.begin()); }
    }
    cout << answer << '\n';
}
