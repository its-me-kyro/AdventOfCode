// 2015 Day 11 Part 1: Corporate Policy
// Original story: https://adventofcode.com/2015/day/11
// Problem: Find next valid password.
// Approach: Increment base-26 strings, skip i/o/l, and check straight plus two distinct nonoverlapping pairs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <bitset>
#include <fstream>
#include <iostream>
#include <string>

void advance(std::string& s) {
    int i = static_cast<int>(s.size()) - 1;
    while (i >= 0 && s[i] == 'z') s[i--] = 'a';
    if (i >= 0) ++s[i];
    auto forbidden = s.find_first_of("iol");
    if (forbidden != std::string::npos) {
        ++s[forbidden];
        std::fill(s.begin() + forbidden + 1, s.end(), 'a');
    }
}

bool valid(const std::string& s) {
    bool straight = false;
    for (std::size_t i = 0; i + 2 < s.size(); ++i) {
        if (s[i] + 1 == s[i + 1] && s[i] + 2 == s[i + 2]) straight = true;
    }
    if (!straight) return false;
    std::bitset<26> pairs;
    for (std::size_t i = 0; i + 1 < s.size();) {
        if (s[i] == s[i + 1]) { pairs.set(s[i] - 'a'); i += 2; }
        else ++i;
    }
    return pairs.count() >= 2;
}

int main() {
    std::ifstream input("input.txt");
    std::string letters;
    input >> letters;
    for (int i = 0; i < 1; ++i) {
        do { advance(letters); } while (!valid(letters));
    }
    std::cout << letters << '\n';
}
