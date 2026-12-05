// 2015 Day 20 Part 1: Infinite Elves and Infinite Houses
// Original story: https://adventofcode.com/2015/day/20
// Problem: Find first house receiving enough presents.
// Approach: Sieve divisors: elf e contributes 10e to every multiple; find first threshold hit.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    long long target;
    if (!(in>>target)) throw std::runtime_error("Missing gift threshold");
    constexpr bool limited = 1==2;
    constexpr long long factor = limited ? 11 : 10;
    // The house's own elf alone supplies enough at this ceiling.
    const auto limit=std::max(1LL,target/factor+(target%factor>0));
    std::vector<long long> gifts(limit+1);
    for (long long elf=1;elf<=limit;++elf) {
        const auto stop=limited && elf<=limit/50 ? elf*50 : limit;
        for (long long h=elf;h<=stop;h+=elf) gifts[h]+=factor*elf;
    }
    for (long long h=1;h<=limit;++h) {
        if (gifts[h]>=target) { std::cout<<h<<'\n'; break; }
    }
}
