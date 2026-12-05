// 2024 Day 22 Part 2: Monkey Market
// Original story: https://adventofcode.com/2024/day/22
// Problem: Find four-change sequence maximizing bananas.
// Approach: Track price differences, add each buyer's first occurrence sale price per four-tuple, maximize totals.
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
std::uint32_t advance(std::uint32_t x){
    constexpr std::uint32_t mask=0xffffffU;
    x=(x^(x<<6U))&mask;
    x=(x^(x>>5U))&mask;
    return (x^(x<<11U))&mask;
}
int main(int argc,char** argv){
    constexpr int part=2, radix=19, drop=radix*radix*radix;
    int rounds=2000;
    if(argc==3&&std::string(argv[1])=="--rounds")rounds=std::stoi(argv[2]);
    if(rounds<0)throw std::invalid_argument("negative rounds");
    std::vector<std::uint64_t> sums(drop*radix);
    std::vector<std::size_t> seen(drop*radix);
    std::size_t buyer=0;
    std::uint64_t total=0,best=0;
    std::ifstream in("input.txt");std::string field;
    while(in>>field){
        if(field.find_first_not_of("0123456789")!=std::string::npos)throw std::invalid_argument("seeds must be nonnegative");
        ++buyer;
        // Compute the two residues directly, even for very long decimal seeds.
        std::uint32_t s=0;int p=0,key=0;
        for(char c:field){int digit=c-'0';s=(s*10U+digit)&0xffffffU;p=digit;}
        for(int i=0;i<rounds;++i){
            s=advance(s);
            if(part==2){
                int price=static_cast<int>(s%10U); key=(key%drop)*radix+(price-p+9); p=price;
                if(i>=3&&seen[key]!=buyer){seen[key]=buyer;sums[key]+=price;best=std::max(best,sums[key]);}
            }
        }
        if(part==1){
            std::uint64_t value=rounds?s:std::stoull(field);
            if(total>std::numeric_limits<std::uint64_t>::max()-value)throw std::overflow_error("sum too large");
            total+=value;
        }
    }
    std::cout<<(part==1?total:best)<<'\n';
}
