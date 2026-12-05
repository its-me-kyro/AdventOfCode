// 2015 Day 19 Part 1: Medicine for Rudolph
// Original story: https://adventofcode.com/2015/day/19
// Problem: Count distinct molecules after one substitution.
// Approach: Find every occurrence of each rule's left side and collect replacements in a set.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("missing input.txt");
    std::vector<std::pair<std::string,std::string>> rules;
    std::string molecule;
    for (std::string line;std::getline(input,line);) {
        const auto first=line.find_first_not_of(" \t\r");
        if (first==std::string::npos) continue;
        line=line.substr(first,line.find_last_not_of(" \t\r")-first+1);
        const auto arrow=line.find(" => ");
        if (arrow==std::string::npos) molecule=line;
        else rules.emplace_back(line.substr(0,arrow),line.substr(arrow+4));
    }
    if (molecule.empty()) throw std::runtime_error("missing molecule");
    std::unordered_set<std::string> variants;
    for (const auto& [before,after]:rules) {
        if (before.empty()) throw std::runtime_error("empty rule");
        for (size_t i=molecule.find(before);i!=std::string::npos;i=molecule.find(before,i+1))
            variants.insert(molecule.substr(0,i)+after+molecule.substr(i+before.size()));
    }
    std::cout << variants.size() << '\n';
}
