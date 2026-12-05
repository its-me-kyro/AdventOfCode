// 2017 Day 9 Part 2: Stream Processing
// Original story: https://adventofcode.com/2017/day/9
// Problem: Count uncanceled garbage characters.
// Approach: Increment count only inside garbage excluding terminators and canceled characters.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
int main() {
    std::ifstream input("input.txt");
    std::string data{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    while (!data.empty() && (data.back() == '\r' || data.back() == '\n')) data.pop_back();
    long long depth = 0, score = 0, count = 0;
    bool garbage = false, cancel = false;
    for (char c : data) {
        if (cancel) cancel = false;
        else if (garbage) {
            if (c == '!') cancel = true;
            else if (c == '>') garbage = false;
            else ++count;
        } else if (c == '<') garbage = true;
        else if (c == '{') score += ++depth;
        else if (c == '}') --depth;
    }
    std::cout << (PART == 1 ? score : count) << '\n';
}
