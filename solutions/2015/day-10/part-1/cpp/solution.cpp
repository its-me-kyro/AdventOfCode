// 2015 Day 10 Part 1: Elves Look, Elves Say
// Original story: https://adventofcode.com/2015/day/10
// Problem: Find sequence length after 40 look-and-say rounds.
// Approach: Run-length encode each maximal group as count followed by digit.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    std::ifstream input("input.txt");
    std::string sequence;
    input >> sequence;
    int rounds = argc == 3 && std::string(argv[1]) == "--rounds" ? std::stoi(argv[2]) : 40;
    while (rounds-- > 0) {
        std::string next;
        next.reserve(sequence.size() * 2);
        for (std::size_t i = 0; i < sequence.size();) {
            auto end = i + 1;
            while (end < sequence.size() && sequence[end] == sequence[i]) ++end;
            next += std::to_string(end - i);
            next += sequence[i];
            i = end;
        }
        sequence.swap(next);
    }
    std::cout << sequence.size() << '\n';
}
