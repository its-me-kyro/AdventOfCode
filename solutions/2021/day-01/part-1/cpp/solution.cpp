// 2021 Day 1 Part 1: Sonar Sweep
// Original story: https://adventofcode.com/2021/day/1
// Problem: Count increases in depth readings.
// Approach: Compare adjacent values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <vector>
int main() {
    std::ifstream in("input.txt");
    std::vector<long long> nums;
    long long n;
    while (in >> n) nums.push_back(n);
    int count = 0;
    for (size_t i = 1; i < nums.size(); ++i) if (nums[i] > nums[i - 1]) count++;
    std::cout << count << "\n";
}
