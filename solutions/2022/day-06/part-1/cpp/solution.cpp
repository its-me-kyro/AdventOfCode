// 2022 Day 6 Part 1: Tuning Trouble
// Original story: https://adventofcode.com/2022/day/6
// Problem: Find first four distinct consecutive characters.
// Approach: Sliding window with frequency map; return ending index when unique count four.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=1;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
int main(){
    std::ifstream in("input.txt"); if(!in) throw std::runtime_error("Missing input.txt");
    std::string s;in>>s;
    const long long n=PART==1?4:14;
    std::array<long long,256> last;last.fill(-1);long long start=0;
    for(long long i=0;i<static_cast<long long>(s.size());++i){
        auto &p=last[static_cast<unsigned char>(s[i])];
        start=std::max(start,p+1);p=i;
        if(i-start+1==n){std::cout<<i+1<<'\n';return 0;}
    }
    std::cout<<"-1\n";
}
