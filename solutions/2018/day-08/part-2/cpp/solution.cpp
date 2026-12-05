// 2018 Day 8 Part 2: Memory Maneuver
// Original story: https://adventofcode.com/2018/day/8
// Problem: Compute root value.
// Approach: Leaves sum metadata; parents use metadata as one-based child references.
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
struct Frame { size_t remaining, metadata; vector<unsigned long long> children; };
int main() {
    ifstream in("input.txt");
    auto read=[&]() {
        unsigned long long n;
        if (!(in>>n)) throw runtime_error("Malformed tree");
        return n;
    };
    auto frame=[&]() { size_t a=read(), b=read();return Frame{a,b,{}}; };
    vector<Frame> todo{frame()};
    unsigned long long total=0, root=0;
    while (!todo.empty()) {
        Frame& node=todo.back();
        if (node.remaining) { --node.remaining;todo.push_back(frame());continue; }
        unsigned long long value=0;
        for (size_t i=0; i<node.metadata; ++i) {
            const auto entry=read();
            total+=entry;
            if (node.children.empty()) value+=entry;
            else if (entry>0 && entry<=node.children.size()) value+=node.children[entry-1];
        }
        todo.pop_back();
        if (todo.empty()) root=value;
        else todo.back().children.push_back(value);
    }
    string extra;
    if (in>>extra) throw runtime_error("Extra tree data");
    cout << (PART==1?total:root) << '\n';
}
