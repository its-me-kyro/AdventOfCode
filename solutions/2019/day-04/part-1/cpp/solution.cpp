// 2019 Day 4 Part 1: Secure Container
// Original story: https://adventofcode.com/2019/day/4
// Problem: Count six-digit nondecreasing passwords with adjacent equal digits.
// Approach: Enumerate range and inspect digit runs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr bool exact=false;

#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    std::string text;
    std::getline(in,text);
    std::smatch m;
    if(!std::regex_match(text,m,std::regex(R"(\s*([0-9]+)-([0-9]+)\s*)"))) throw std::runtime_error("expected a low-high range");
    const auto lo=std::stoll(m[1]),hi=std::stoll(m[2]);
    if(lo>hi) throw std::runtime_error("range must be ascending");
    unsigned count=0;
    for(auto n=std::max(lo,100000LL);n<=std::min(hi,999999LL);++n){
        const auto s=std::to_string(n);
        std::vector<int> runs;
        bool rising=true;
        for(std::size_t i=0;i<s.size();++i){
            if(i&&s[i]<s[i-1]){rising=false;break;}
            if(i&&s[i]==s[i-1]) ++runs.back();
            else runs.push_back(1);
        }
        count+=rising&&std::any_of(runs.begin(),runs.end(),[](int k){return exact?k==2:k>=2;});
    }
    std::cout<<count<<'\n';
}
