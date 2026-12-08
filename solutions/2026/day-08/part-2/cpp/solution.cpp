// 2026 Day 8 Part 2: Word Pass
// Original story: https://adventofcode.com/2026/day/8
// Problem: Extract the password after adding 100 trillion to the starting position.
// Approach: Use the same backward index lookup with integer arithmetic; never construct the full string.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.9

#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

using U64 = std::uint64_t;
constexpr U64 SHIFT = 100000000000000ULL;

std::pair<U64, U64> triangular_factors(U64 n) {
    // Divide the even factor before multiplying.
    return n % 2 == 0 ? std::make_pair(n / 2, n + 1)
                      : std::make_pair(n, n / 2 + 1);
}

bool triangular_at_most(U64 n, U64 limit) {
    const auto [a, b] = triangular_factors(n);
    return a <= limit / b;
}

char letter_at(const std::string& seed, U64 index) {
    while (index >= seed.size()) {
        const U64 extra = index - seed.size();
        U64 lo = 0, hi = 1;
        // The first failing power of two is at most 2^33 for any U64 extra.
        while (triangular_at_most(hi, extra)) hi *= 2;
        while (lo + 1 < hi) {
            const U64 mid = lo + (hi - lo) / 2;
            if (triangular_at_most(mid, extra)) lo = mid;
            else hi = mid;
        }
        const auto [a, b] = triangular_factors(lo);
        const U64 offset = extra - a * b;
        index = 2 * lo - offset;
    }
    return seed[static_cast<std::size_t>(index)];
}

std::string trim(const std::string& text) {
    auto first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

U64 read_number(const std::string& s) {
    if (s.empty() || s.find_first_not_of("0123456789") != std::string::npos)
        throw std::runtime_error("Expected an unsigned decimal integer");
    return std::stoull(s);
}

std::string solve(std::istream& input) {
    std::map<std::string, std::string> fields;
    for (std::string line; std::getline(input, line);) {
        if (trim(line).empty()) continue;
        auto colon = line.find(':');
        if (colon == std::string::npos) throw std::runtime_error("Expected a colon");
        fields[trim(line.substr(0, colon))] = trim(line.substr(colon + 1));
    }
    const std::string& seed = fields.at("Seed");
    const U64 start = read_number(fields.at("Password start"));
    const U64 length = read_number(fields.at("Password length"));
    if (seed.empty() || start == 0) throw std::runtime_error("Seed and positive start required");
    U64 index = start - 1;
    const U64 maximum = std::numeric_limits<U64>::max();
    if (index > maximum - SHIFT) throw std::runtime_error("Shifted index exceeds 64 bits");
    index += SHIFT;
    if (length && length - 1 > maximum - index)
        throw std::runtime_error("Last index exceeds 64 bits");
    std::string result;
    if (length > result.max_size()) throw std::runtime_error("Password length is too large");
    result.reserve(static_cast<std::size_t>(length));
    for (U64 i = 0; i < length; ++i) result.push_back(letter_at(seed, index + i));
    return result;
}

int main(int argc, char** argv) {
    try {
        std::ifstream input(argc > 1 ? argv[1] : "input.txt");
        if (!input) throw std::runtime_error("Could not open input file");
        std::cout << solve(input) << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
