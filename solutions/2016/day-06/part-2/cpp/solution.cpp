// 2016 Day 6 Part 2: Signals and Noise
// Original story: https://adventofcode.com/2016/day/6
// Problem: Recover least common letter per column.
// Approach: Choose minimum positive frequency in each column.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
int main() {
    constexpr int part = 2;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    std::vector<std::map<char,size_t>> count;
    for (std::string line; std::getline(input,line);) {
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        if(line.empty()) continue;
        if(count.empty()) count.resize(line.size());
        if(line.size()!=count.size()) throw std::runtime_error("Message rows must all have the same width");
        for(size_t i=0;i<line.size();++i) ++count[i][line[i]];
    }
    for(const auto &column : count) {
        auto best=column.begin();
        for(auto it=column.begin();it!=column.end();++it)
            if(part==1?it->second>best->second:it->second<best->second) best=it;
        std::cout<<best->first;
    }
    std::cout<<'\n';
}
