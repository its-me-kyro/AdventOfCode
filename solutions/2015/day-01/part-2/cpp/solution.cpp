// 2015 Day 1 Part 2: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Find the first basement entry.
// Approach: Scan prefix sums; return the first 1-based index with value -1.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    std::string data;
    std::getline(in, data);
    int floor = 0;
    for (size_t i = 0; i < data.size(); ++i) {
        floor += data[i] == '(' ? 1 : data[i] == ')' ? -1 : 0;
        if (floor == -1) { std::cout << (i + 1) << "\n"; return 0; }
    }
}
