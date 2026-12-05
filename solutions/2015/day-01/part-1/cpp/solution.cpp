// 2015 Day 1 Part 1: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Compute Santa's final floor from parentheses.
// Approach: Sum +1 for opening and -1 for closing.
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
    for (char c : data) floor += c == '(' ? 1 : c == ')' ? -1 : 0;
    std::cout << floor << "\n";
}
