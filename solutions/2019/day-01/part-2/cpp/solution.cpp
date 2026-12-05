// 2019 Day 1 Part 2: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Include fuel's own fuel.
// Approach: Repeat formula until nonpositive and accumulate positive values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
int main() {
    std::ifstream in("input.txt");
    long long sum = 0, mass;
    while (in >> mass) {
        while (true) {
            mass = mass / 3 - 2;
            if (mass <= 0) break;
            sum += mass;
        }
    }
    std::cout << sum << "\n";
}
