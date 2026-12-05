// 2018 Day 9 Part 1: Marble Mania
// Original story: https://adventofcode.com/2018/day/9
// Problem: Find high score in marble game.
// Approach: Use deque rotations for normal insertion and special multiple-of-23 removal.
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
    string line; getline(in,line);
    smatch match;
    if (!regex_search(line,match,regex(R"((\d+) players; last marble is worth (\d+) points)")))
        throw runtime_error("Invalid marble rules");
    const size_t players=stoull(match[1].str());
    const auto base=stoull(match[2].str());
    const auto multiplier=(PART==2?100u:1u);
    if (!players || base>=(uint64_t(numeric_limits<uint32_t>::max())/multiplier)) throw runtime_error("Invalid circle size");
    const auto limit=static_cast<uint32_t>(base*multiplier);
    vector<uint32_t> prev(size_t(limit)+1), next(size_t(limit)+1);
    vector<uint64_t> scores(players);
    uint32_t current=0;
    for (uint32_t marble=1; marble<=limit; ++marble) {
        if (marble%23) {
            const auto left=next[current], right=next[left];
            prev[marble]=left;next[marble]=right;
            next[left]=marble;prev[right]=marble;
            current=marble;
        } else {
            auto removed=current;
            for (int i=0; i<7; ++i) removed=prev[removed];
            const auto left=prev[removed], right=next[removed];
            next[left]=right;prev[right]=left;
            scores[(marble-1)%players]+=static_cast<uint64_t>(marble)+removed;
            current=right;
        }
    }
    cout << *max_element(scores.begin(),scores.end()) << '\n';
}
