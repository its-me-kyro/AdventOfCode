// 2021 Day 20 Part 1: Trench Map
// Original story: https://adventofcode.com/2021/day/20
// Problem: Count lit pixels after two enhancements.
// Approach: Track finite region plus infinite background bit, use 9-bit lookup and update background.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>

int main() {
    constexpr int steps = 1 == 1 ? 2 : 50;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("no input.txt");
    std::string line, rule;
    while (std::getline(input,line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;
        rule += line;
    }
    if (rule.size() != 512 || rule.find_first_not_of(".#") != std::string::npos)
        throw std::runtime_error("invalid enhancement algorithm");
    std::set<std::pair<int,int>> different;
    int rows = 0;
    std::size_t width = 0;
    while (std::getline(input,line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) break;
        if (rows == 0) width = line.size();
        if (width != line.size() || line.find_first_not_of(".#") != std::string::npos)
            throw std::runtime_error("invalid image");
        for (int x = 0; x < static_cast<int>(width); ++x)
            if (line[x] == '#') different.emplace(x,rows);
        ++rows;
    }
    if (!rows) throw std::runtime_error("missing image");
    bool background = false;
    for (int step = 0; step < steps; ++step) {
        const bool next_background = rule[background ? 511 : 0] == '#';
        std::set<std::pair<int,int>> output;
        if (!different.empty()) {
            int l = std::numeric_limits<int>::max(), r = std::numeric_limits<int>::min();
            int t = l, b = r;
            for (auto [x,y] : different) {
                l=std::min(l,x); r=std::max(r,x); t=std::min(t,y); b=std::max(b,y);
            }
            for (int y=t-1; y<=b+1; ++y) for(int x=l-1; x<=r+1; ++x) {
                int index=0;
                for(int dy=-1;dy<=1;++dy) for(int dx=-1;dx<=1;++dx)
                    index=2*index+(background != (different.count({x+dx,y+dy}) != 0));
                if ((rule[index]=='#') != next_background) output.emplace(x,y);
            }
        }
        different.swap(output);
        background=next_background;
    }
    if (background) std::cout << "infinite\n";
    else std::cout << different.size() << '\n';
}
