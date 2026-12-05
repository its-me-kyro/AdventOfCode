// 2016 Day 4 Part 1: Security Through Obscurity
// Original story: https://adventofcode.com/2016/day/4
// Problem: Sum sector IDs of real rooms.
// Approach: Sort letter frequencies descending then alphabetically; compare checksum.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>
int main() {
    constexpr int part = 1;
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Could not open input.txt");
    const std::regex room(R"(^([a-z-]+)-(\d+)\[([a-z]{5})\]$)");
    long long total=0;
    std::vector<long long> matches;
    for (std::string line; std::getline(input,line);) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        if (line.empty()) continue;
        std::smatch parsed;
        if (!std::regex_match(line,parsed,room)) throw std::runtime_error("Invalid room entry");
        const std::string name=parsed[1];
        std::array<int,26> count{};
        for (const char c : name) if (c!='-') ++count[c-'a'];
        std::vector<int> present;
        for (int c=0;c<26;++c) if(count[c]) present.push_back(c);
        std::sort(present.begin(),present.end(),[&](int a,int b){return count[a]!=count[b]?count[a]>count[b]:a<b;});
        std::string checksum;
        for (size_t i=0;i<5 && i<present.size();++i) checksum+=char('a'+present[i]);
        if (checksum!=parsed[3].str()) continue;
        const auto sector=std::stoll(parsed[2]);
        total+=sector;
        if (part==2) {
            std::string decrypted;
            for (char c:name) decrypted += c=='-'?' ':char('a'+(c-'a'+sector%26)%26);
            if(decrypted=="northpole object storage") matches.push_back(sector);
        }
    }
    if(part==1) std::cout<<total<<'\n';
    else {
        if(matches.size()!=1) throw std::runtime_error("Expected exactly one real northpole object storage room");
        std::cout<<matches[0]<<'\n';
    }
}
