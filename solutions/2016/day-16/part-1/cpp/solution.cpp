// 2016 Day 16 Part 1: Dragon Checksum
// Original story: https://adventofcode.com/2016/day/16
// Problem: Generate disk data and checksum for size 272.
// Approach: Expand with reverse complemented suffix; trim and reduce equal bit pairs until odd length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
using Num=std::uint64_t;
int prefix(const std::vector<Num>& lengths,const std::vector<int>& base,std::size_t level,Num count) {
    if(!level)return base.at(count);
    const Num n=lengths[level-1];
    if(count<=n)return prefix(lengths,base,level-1,count);
    const Num tail=count-n-1;
    return prefix(lengths,base,level-1,n-tail)^int(tail&1);
}
int main(int argc,char** argv) {
    Num size=272;
    if(argc==3&&std::string(argv[1])=="--size")size=std::stoull(argv[2]);
    else if(argc!=1)throw std::runtime_error("Expected --size N");
    std::ifstream input("input.txt");
    std::string seed;
    if(!(input>>seed)||seed.find_first_not_of("01")!=std::string::npos||!size)throw std::runtime_error("Expected binary seed and positive disk size");
    std::vector<Num> lengths{seed.size()};
    while(lengths.back()<size) {
        if(lengths.back()>(std::numeric_limits<Num>::max()-1)/2)throw std::overflow_error("Disk length exceeds supported range");
        lengths.push_back(lengths.back()*2+1);
    }
    std::vector<int> base{0};
    for(char c:seed)base.push_back(base.back()^(c-'0'));
    const Num block=size&(Num(0)-size);
    int previous=0;
    for(Num end=block;;end+=block) {
        const int current=prefix(lengths,base,lengths.size()-1,end);
        std::cout<<(current^previous^(block>1));
        previous=current;
        if(end==size)break;
    }
    std::cout<<'\n';
}
