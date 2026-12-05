// 2021 Day 21 Part 2: Dirac Dice
// Original story: https://adventofcode.com/2021/day/21
// Problem: Find maximum universe wins with quantum dice.
// Approach: Memoized recursion on positions/scores/turn, weight sums of three dice by multiplicity.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
using Count=std::uint64_t;
void accumulate(Count& target, Count n, Count value) {
    if(value>(std::numeric_limits<Count>::max()-target)/n)
        throw std::overflow_error("universe count out of range");
    target+=n*value;
}
std::map<std::array<int,4>,std::pair<Count,Count>> memo;
std::pair<Count,Count> quantum(int current,int other,int score,int other_score) {
    const std::array<int,4> key{current,other,score,other_score};
    if (auto it=memo.find(key);it!=memo.end())return it->second;
    constexpr std::array<Count,7> weights{1,3,6,7,6,3,1};
    Count a=0,b=0;
    for(int i=0;i<7;++i) {
        const int p=(current+i+3)%10,s=score+p+1;
        if(s>=21) accumulate(a,weights[i],1);
        else {
            const auto [o,c]=quantum(other,p,other_score,s);
            accumulate(a,weights[i],c);
            accumulate(b,weights[i],o);
        }
    }
    return memo.emplace(key,std::make_pair(a,b)).first->second;
}
int main() {
    std::ifstream input("input.txt");
    std::string line;
    std::array<int,2> p{};
    for(int& start:p) {
        if(!std::getline(input,line)) throw std::runtime_error("missing starting position");
        const auto colon=line.rfind(':');
        if(colon==std::string::npos) throw std::runtime_error("missing ':'");
        start=std::stoi(line.substr(colon+1))-1;
        if(start<0 || start>=10) throw std::runtime_error("invalid starting position");
    }
    if constexpr (2==1) {
        int turn=0,rolls=0;
        std::array<int,2> scores{};
        for(;;turn=1-turn) {
            int move=0;
            for(int i=0;i<3;++i) move += rolls++ % 100 + 1;
            p[turn]=(p[turn]+move)%10;
            scores[turn]+=p[turn]+1;
            if(scores[turn]>=1000) {
                std::cout << rolls*scores[1-turn] << '\n';
                break;
            }
        }
    } else {
        const auto [a,b]=quantum(p[0],p[1],0,0);
        std::cout << std::max(a,b) << '\n';
    }
}
