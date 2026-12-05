// 2019 Day 1 Part 1: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Sum fuel per module mass.
// Approach: Compute floor(m/3)-2 for each mass.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <string>
int main() {
    std::ifstream in("input.txt");
    long long sum = 0, mass;
    while (in >> mass) sum += mass / 3 - 2;
    std::cout << sum << "\n";
}
