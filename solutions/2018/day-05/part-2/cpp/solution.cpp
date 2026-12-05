// 2018 Day 5 Part 2: Alchemical Reduction
// Original story: https://adventofcode.com/2018/day/5
// Problem: Find shortest after removing one unit type.
// Approach: Filter each letter case-insensitively and rerun stack.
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
constexpr int PART = 2;
int main() {
    ifstream in("input.txt");
    string polymer;
    in >> polymer;
    auto remain = [&](unsigned omit) {
        string stack;
        stack.reserve(polymer.size());
        for (unsigned char unit : polymer) {
            if ((unit | 32u) == omit) continue;
            if (!stack.empty() && (static_cast<unsigned char>(stack.back()) ^ unit) == 32) stack.pop_back();
            else stack.push_back(static_cast<char>(unit));
        }
        return stack.size();
    };
    auto answer = remain(0);
    if (PART == 2) for (unsigned letter = 'a'; letter <= 'z'; ++letter) answer = min(answer, remain(letter));
    cout << answer << '\n';
}
