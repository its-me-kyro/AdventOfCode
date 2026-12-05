// 2015 Day 25 Part 1: Let It Snow
// Original story: https://adventofcode.com/2015/day/25
// Problem: Find code at a specified diagonal grid coordinate.
// Approach: Compute its diagonal sequence index and use modular exponentiation of the multiplier.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <regex>
#include <stdexcept>
#include <string>

uint64_t residue(const std::string& number,uint64_t modulus) {
    uint64_t result=0;
    for (char c:number) result=(result*10+unsigned(c-'0'))%modulus;
    return result;
}
int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("missing input.txt");
    const std::string text((std::istreambuf_iterator<char>(input)),{});
    const std::regex named(R"(row\s+(\d+)\s*,?\s*column\s+(\d+))",std::regex::icase);
    const std::regex pair(R"(^\s*(\d+)[,\s]+(\d+)\s*$)");
    std::smatch match;
    if ((!std::regex_search(text,match,named) && !std::regex_match(text,match,pair)) ||
        match[1].str().find_first_not_of('0')==std::string::npos ||
        match[2].str().find_first_not_of('0')==std::string::npos)
        throw std::runtime_error("expected positive row and column");
    // The prime modulus permits Fermat reduction, so the triangular index
    // can be evaluated modulo its exponent period without wide integers.
    constexpr uint64_t mod=33554393, period=mod-1, twice=2*period;
    const auto r=residue(match[1].str(),twice), c=residue(match[2].str(),twice);
    auto d=(r+c+twice-2)%twice;
    auto power=(d*(d+1)/2+c+period-1)%period;
    uint64_t base=252533,result=20151125;
    while (power) {
        if (power&1) result=result*base%mod;
        base=base*base%mod;
        power>>=1;
    }
    std::cout << result << '\n';
}
