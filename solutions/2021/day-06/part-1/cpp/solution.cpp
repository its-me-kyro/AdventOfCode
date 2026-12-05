// 2021 Day 6 Part 1: Lanternfish
// Original story: https://adventofcode.com/2021/day/6
// Problem: Find population after 80 days.
// Approach: Track counts by timer; shift buckets and add births to timers six and eight.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

int main(int argc,char** argv) {
    using u64=std::uint64_t;
    auto plus=[](u64 a,u64 b){
        if (a>std::numeric_limits<u64>::max()-b) throw std::overflow_error("Population exceeds 64 bits");
        return a+b;
    };
    long long days=PART==1?80:256;
    if(argc!=1) {
        if(argc!=3||std::string(argv[1])!="--days") throw std::runtime_error("Use --days N");
        std::size_t end=0;
        const std::string s=argv[2];days=std::stoll(s,&end);
        if(end!=s.size()||days<0) throw std::runtime_error("Days must be nonnegative");
    }
    std::ifstream in("input.txt");
    std::array<u64,9> counts{};
    std::string tok;
    while(std::getline(in,tok,',')) {
        const auto begin=tok.find_first_not_of(" \t\r\n");
        if(begin==std::string::npos) continue;
        const auto end=tok.find_last_not_of(" \t\r\n");
        if(begin!=end||tok[begin]<'0'||tok[begin]>'8') throw std::runtime_error("Timer outside 0–8");
        ++counts[tok[begin]-'0'];
    }
    for(long long step=0;step<days;++step) {
        const auto births=counts[0];
        for(unsigned i=0;i<8;++i) counts[i]=counts[i+1];
        counts[8]=births;counts[6]=plus(counts[6],births);
    }
    u64 answer=0;
    for(auto n:counts) answer=plus(answer,n);
    std::cout<<answer<<'\n';
}
