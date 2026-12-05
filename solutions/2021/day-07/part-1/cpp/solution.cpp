// 2021 Day 7 Part 1: The Treachery of Whales
// Original story: https://adventofcode.com/2021/day/7
// Problem: Minimize linear alignment fuel.
// Approach: Use median of positions and sum absolute distances.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    std::vector<long long> a;
    std::string tok;
    long long sum=0;
    while(std::getline(in,tok,',')) {
        const auto x=std::stoll(tok);
        if(x < -1000000000LL || x > 1000000000LL || a.size()>=1000000000ULL)
            throw std::runtime_error("Outside supported coordinate or record range");
        a.push_back(x);sum+=x;
    }
    if(a.empty()) throw std::runtime_error("No positions");
    const auto cost=[&](long long p){
        std::uint64_t n=0;
        for(auto v:a) {
            std::uint64_t d=std::abs(v-p);
            const auto add=PART==1?d:d*(d+1)/2;
            if(n>std::numeric_limits<std::uint64_t>::max()-add) throw std::overflow_error("Fuel exceeds 64 bits");
            n+=add;
        }
        return n;
    };
    if(PART==1) {
        auto mid=a.begin()+a.size()/2;
        std::nth_element(a.begin(),mid,a.end());
        std::cout<<cost(*mid)<<'\n';
    } else {
        const auto count=static_cast<long long>(a.size());
        const auto p=sum/count-(sum%count<0?1:0);
        std::cout<<std::min(cost(p),cost(p+1))<<'\n';
    }
}
