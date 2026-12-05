// 2015 Day 17 Part 2: No Such Thing as Too Much
// Original story: https://adventofcode.com/2015/day/17
// Problem: Count solutions using the fewest containers.
// Approach: Track counts by number chosen and return the first nonzero bucket.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    const int target = argc == 3 && std::string(argv[1]) == "--liters" ? std::stoi(argv[2]) : 150;
    std::ifstream input("input.txt");
    std::vector<int> sizes;
    for (int size; input >> size;) sizes.push_back(size);
    std::vector<std::vector<unsigned long long>> ways(target + 1,
        std::vector<unsigned long long>(sizes.size() + 1));
    ways[0][0] = 1;
    // Descending loops ensure this container is not reused in the same iteration.
    for (size_t i = 0; i < sizes.size(); ++i)
        for (int volume = target; volume >= sizes[i]; --volume)
            for (size_t count = i + 1; count > 0; --count)
                ways[volume][count] += ways[volume - sizes[i]][count - 1];
    const auto& answers = ways[target];
    if (2 == 1) {
        std::cout << std::accumulate(answers.begin(), answers.end(), 0ULL) << '\n';
    } else {
        const auto first = std::find_if(answers.begin(), answers.end(), [](auto n) { return n != 0; });
        std::cout << (first == answers.end() ? 0 : *first) << '\n';
    }
}
