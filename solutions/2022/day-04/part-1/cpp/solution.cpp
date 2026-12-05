// 2022 Day 4 Part 1: Camp Cleanup
// Original story: https://adventofcode.com/2022/day/4
// Problem: Count fully contained assignment intervals.
// Approach: Compare endpoints for either containment direction.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=1;
#include <fstream>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
int main(){
    std::ifstream in("input.txt"); if(!in) throw std::runtime_error("Missing input.txt");
    const std::regex pair(R"(\s*(\d+)-(\d+),(\d+)-(\d+)\s*)");
    std::string line; std::size_t answer=0; std::smatch m;
    while(std::getline(in,line)){
        if(line.find_first_not_of(" \t\r")==std::string::npos) continue;
        if(!std::regex_match(line,m,pair)) throw std::runtime_error("Invalid interval pair");
        const auto a=std::stoull(m[1]),b=std::stoull(m[2]),c=std::stoull(m[3]),d=std::stoull(m[4]);
        if(a>b||c>d) throw std::runtime_error("Reversed interval");
        answer+=PART==1 ? (a<=c&&d<=b)||(c<=a&&b<=d) : (a<=d&&c<=b);
    }
    std::cout<<answer<<'\n';
}
