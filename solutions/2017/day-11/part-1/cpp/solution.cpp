// 2017 Day 11 Part 1: Hex Ed
// Original story: https://adventofcode.com/2017/day/11
// Problem: Find hex-grid distance after path.
// Approach: Track cube coordinates and use max absolute coordinate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
int main() {
    std::ifstream f("input.txt"); if(!f) return 1;
    const std::unordered_map<std::string,std::array<int,3>> moves={
        {"n",{0,1,-1}},{"ne",{1,0,-1}},{"se",{1,-1,0}},{"s",{0,-1,1}},{"sw",{-1,0,1}},{"nw",{-1,1,0}}};
    long long x=0,y=0,z=0,furthest=0;
    std::string token;
    while(std::getline(f,token,',')) {
        std::istringstream in(token);std::string step;
        if(!(in>>step))continue;
        const auto& d=moves.at(step);
        x+=d[0];y+=d[1];z+=d[2];
        furthest=std::max({furthest,std::llabs(x),std::llabs(y),std::llabs(z)});
    }
    std::cout<<(1==1?std::max({std::llabs(x),std::llabs(y),std::llabs(z)}):furthest)<<'\n';
}
