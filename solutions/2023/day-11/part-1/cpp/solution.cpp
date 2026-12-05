// 2023 Day 11 Part 1: Cosmic Expansion
// Original story: https://adventofcode.com/2023/day/11
// Problem: Sum pairwise distances after empty rows/cols expand.
// Approach: Transform coordinates by prefix count of empty rows/columns, sum Manhattan distances.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using U=std::uint64_t;
U add(U a,U b){if(b>std::numeric_limits<U>::max()-a)throw std::overflow_error("distance sum");return a+b;}
U mul(U a,U b){if(a&&b>std::numeric_limits<U>::max()/a)throw std::overflow_error("expanded distance");return a*b;}
int main(int argc,char** argv){
    constexpr int part=1;
    U factor=part==1?2:1000000;
    if(argc>1){
        if(argc!=3||std::string(argv[1])!="--factor"||std::string(argv[2]).find_first_not_of("0123456789")!=std::string::npos)
            throw std::runtime_error("expected --factor N");
        factor=std::stoull(argv[2]);
    }
    if(!factor)throw std::runtime_error("positive expansion factor required");
    std::ifstream in("input.txt");std::string line;std::vector<U> ys,xs;U y=0;
    while(std::getline(in,line)){
        for(U x=0;x<line.size();++x)if(line[x]=='#'){ys.push_back(y);xs.push_back(x);}
        ++y;
    }
    auto total=[&](std::vector<U>& v){
        if(v.empty())return U{0};
        std::sort(v.begin(),v.end());
        U prev=v[0],ans=0;
        for(U i=1;i<v.size();++i){
            if(v[i]==prev)continue;
            // There are gap-1 empty coordinates between occupied coordinates.
            U gap=v[i]-prev;
            U expanded=add(gap,mul(factor-1,gap-1));
            ans=add(ans,mul(mul(i,v.size()-i),expanded));
            prev=v[i];
        }
        return ans;
    };
    std::cout<<add(total(ys),total(xs))<<'\n';
}
