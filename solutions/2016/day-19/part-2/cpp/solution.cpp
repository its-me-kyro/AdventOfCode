// 2016 Day 19 Part 2: An Elephant Named Joseph
// Original story: https://adventofcode.com/2016/day/19
// Problem: Remove elf opposite instead.
// Approach: Use power-of-three piecewise formula or two deques.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
int main() {
    std::ifstream input("input.txt");
    std::string token;
    input >> token;
    if (token.empty() || token.find_first_not_of("0123456789") != std::string::npos)
        throw std::runtime_error("Expected a positive integer");
    const std::uint64_t n = std::stoull(token);
    if (!n) throw std::runtime_error("The circle must contain at least one elf");
    std::uint64_t power = 1, winner;
    if (2 == 1) {
        while (power <= n / 2) power *= 2;
        winner = 2 * (n - power) + 1;
    } else {
        while (power <= n / 3) power *= 3;
        if (n == power) winner = n;
        else if (n - power <= power) winner = n - power;
        else winner = power + 2 * (n - 2 * power);
    }
    std::cout << winner << '\n';
}
