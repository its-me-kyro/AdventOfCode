// 2016 Day 7 Part 1: Internet Protocol Version 7
// Original story: https://adventofcode.com/2016/day/7
// Problem: Count addresses with TLS support.
// Approach: Split bracketed and unbracketed segments; require ABBA outside and none inside.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
bool abba(const std::string& s) {
    for(size_t i=3;i<s.size();++i) if(s[i]==s[i-3] && s[i-1]==s[i-2] && s[i]!=s[i-1]) return true;
    return false;
}
bool supports(const std::string& line) {
    constexpr int part=1;
    bool outerAbba=false, innerAbba=false, inside=false;
    std::string segment;
    std::set<std::pair<char,char>> outsidePairs, insidePairs;
    const auto inspect = [&]{
        if(part==1) (inside?innerAbba:outerAbba) |= abba(segment);
        else for(size_t i=2;i<segment.size();++i)
            if(segment[i]==segment[i-2] && segment[i]!=segment[i-1]) {
                if(inside) insidePairs.emplace(segment[i-1],segment[i]);
                else outsidePairs.emplace(segment[i],segment[i-1]);
            }
    };
    for(char c:line) {
        if(c=='['||c==']') {inspect();segment.clear();inside=c=='[';}
        else segment+=c;
    }
    inspect();
    if(part==1) return outerAbba && !innerAbba;
    for(auto pair:outsidePairs) if(insidePairs.count(pair)) return true;
    return false;
}
int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    size_t count=0;
    for(std::string line; std::getline(input,line);) {
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        count+=supports(line);
    }
    std::cout<<count<<'\n';
}
