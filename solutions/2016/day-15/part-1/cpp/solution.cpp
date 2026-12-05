// 2016 Day 15 Part 1: Timing is Everything
// Original story: https://adventofcode.com/2016/day/15
// Problem: Find earliest capsule release satisfying disc alignments.
// Approach: Solve t+i+start congruent to zero modulo each disc size using incremental CRT.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>
struct Disc {long long n,size,time,start;};
int main() {
    std::ifstream input("input.txt");
    std::vector<Disc> discs;
    std::string line;
    const std::regex number("-?[0-9]+");
    long long last=0;
    while(std::getline(input,line)) {
        if(line.empty()) continue;
        std::vector<long long> v;
        for(std::sregex_iterator i(line.begin(),line.end(),number),end;i!=end;++i) v.push_back(std::stoll(i->str()));
        if(v.size()!=4 || v[1]<1) throw std::runtime_error("Invalid disc");
        discs.push_back({v[0],v[1],v[2],v[3]});
        if(v[0]>last)last=v[0];
    }
    if(1==2) discs.push_back({last+1,11,0,0});
    const auto mod=[](long long a,long long m){long long q=a%m;return q<0?q+m:q;};
    long long t=0,step=1;
    for(const auto& disc:discs) {
        const auto m=disc.size;
        const auto addmod=[&](long long a,long long b){return a>=m-b?a-(m-b):a+b;};
        const auto target=addmod(addmod(mod(-mod(disc.start,m),m),mod(disc.time,m)),mod(-mod(disc.n,m),m));
        const auto g=std::gcd(step,m);
        if(target%g!=t%g) throw std::runtime_error("Disc constraints are inconsistent");
        if(step>std::numeric_limits<long long>::max()/(m/g)) throw std::overflow_error("Disc period exceeds signed 64-bit range");
        while(t%m!=target) t+=step;
        step*=m/g;
    }
    std::cout<<t<<'\n';
}
