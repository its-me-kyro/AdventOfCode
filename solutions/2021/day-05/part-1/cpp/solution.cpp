// 2021 Day 5 Part 1: Hydrothermal Venture
// Original story: https://adventofcode.com/2021/day/5
// Problem: Count overlaps of horizontal/vertical segments.
// Approach: Enumerate inclusive integer points and count frequency.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>

int main() {
    std::ifstream in("input.txt");
    std::map<std::pair<long long,long long>,unsigned> counts;
    const std::regex pattern(R"(\s*(-?\d+),(-?\d+)\s*->\s*(-?\d+),(-?\d+)\s*)");
    const auto checked=[](const std::string& s){
        const auto v=std::stoll(s);
        if(v < -1000000000000LL || v > 1000000000000LL)
            throw std::runtime_error("Coordinate outside supported integer range");
        return v;
    };
    std::string line;
    while (std::getline(in,line)) {
        if (line.find_first_not_of(" \t\r\n")==std::string::npos) continue;
        std::smatch m;
        if (!std::regex_match(line,m,pattern)) throw std::runtime_error("Malformed segment");
        auto x=checked(m[1]), y=checked(m[2]), a=checked(m[3]), b=checked(m[4]);
        auto dx=a-x,dy=b-y;
        if(dx&&dy) {
            if(PART==1) continue;
            if(std::abs(dx)!=std::abs(dy)) throw std::runtime_error("Expected a 45-degree diagonal");
        }
        const auto sx=(dx>0)-(dx<0),sy=(dy>0)-(dy<0);
        for(long long k=0;k<=std::max(std::abs(dx),std::abs(dy));++k) ++counts[{x+k*sx,y+k*sy}];
    }
    std::size_t result=0;
    for(const auto& p:counts) result+=p.second>=2;
    std::cout<<result<<'\n';
}
