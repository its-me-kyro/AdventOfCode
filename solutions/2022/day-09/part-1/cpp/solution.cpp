// 2022 Day 9 Part 1: Rope Bridge
// Original story: https://adventofcode.com/2022/day/9
// Problem: Count tail positions of two-knot rope.
// Approach: Move head then adjust tail by sign of each delta when Chebyshev distance exceeds one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=1;
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
int main(){
    std::ifstream in("input.txt");if(!in) throw std::runtime_error("Missing input.txt");
    using Point=std::pair<long long,long long>;
    std::vector<Point> rope(PART==1?2:10,{0,0});std::set<Point> seen{{0,0}};
    std::string line;
    while(std::getline(in,line)){
        if(line.find_first_not_of(" \t\r")==std::string::npos) continue;
        std::istringstream fields(line);char c;long long n;std::string extra;
        if(!(fields>>c>>n)||n<0||std::string("RLUD").find(c)==std::string::npos||fields>>extra)
            throw std::runtime_error("Invalid move");
        const int dx=(c=='R')-(c=='L'),dy=(c=='U')-(c=='D');
        for(;n>0;--n){
            rope[0].first+=dx;rope[0].second+=dy;
            for(std::size_t i=1;i<rope.size();++i){
                auto& p=rope[i];const auto& prev=rope[i-1];
                const auto a=prev.first-p.first,b=prev.second-p.second;
                if(std::max(std::llabs(a),std::llabs(b))<=1) break;
                p.first+=(a>0)-(a<0);p.second+=(b>0)-(b<0);
            }
            seen.insert(rope.back());
        }
    }
    std::cout<<seen.size()<<'\n';
}
