// 2026 Day 5 Part 1: Rhythmic Factory
// Original story: https://adventofcode.com/2026/day/5
// Problem: Find the sum of the distinct display values you can reach from zero in at most three button presses.
// Approach: Track newly discovered values one press at a time. Apply every button to each current value and add each display value only once.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.7

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

// Use wide integers so intermediate results are not rounded or wrapped.
using Number = unsigned __int128;
using Button = std::function<Number(Number)>;
constexpr Number LIMIT = ~Number(0);

Number multiply(Number a, Number b) {
    if (b && a > LIMIT / b) throw std::overflow_error("Display exceeds integer range");
    return a * b;
}

Number add(Number a, Number b) {
    if (a > LIMIT - b) throw std::overflow_error("Display exceeds integer range");
    return a + b;
}

std::string digits(Number n, unsigned base = 10) {
    std::string text;
    do {
        text.push_back(char('0' + n % base));
        n /= base;
    } while (n);
    std::reverse(text.begin(), text.end());
    return text;
}

Number decimal(const std::string& text) {
    Number n = 0;
    for (char c : text) n = add(multiply(n, 10), c - '0');
    return n;
}

Button parse_button(const std::string& label) {
    if (label == "oct") return [](Number n) { return decimal(digits(n, 8)); };
    if (label == "bksp") return [](Number n) { return n / 10; };
    const std::regex replacement(R"(([0-9]+)->([0-9]+))");
    const std::regex operand(R"(([*/]?)([0-9]+))");
    std::smatch match;
    if (std::regex_match(label, match, replacement)) {
        const std::string from = match[1], to = match[2];
        return [from, to](Number n) {
            auto text = digits(n);
            std::size_t pos = 0;
            while ((pos = text.find(from, pos)) != std::string::npos) {
                text.replace(pos, from.size(), to);
                pos += to.size();
            }
            return decimal(text);
        };
    }
    if (std::regex_match(label, match, operand)) {
        const std::string op = match[1], raw = match[2];
        const Number amount = decimal(raw);
        if (op == "*") return [amount](Number n) { return multiply(n, amount); };
        if (op == "/" && amount) return [amount](Number n) { return n / amount; };
        if (op.empty()) {
            return [raw](Number n) { return decimal(digits(n) + raw); };
        }
    }
    throw std::invalid_argument("Unknown button: " + label);
}

int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("Cannot open input.txt");
    const std::string text{std::istreambuf_iterator<char>(input), {}};
    const std::regex bracket(R"(\[([^\[\]]+)\])");
    std::vector<Button> buttons;
    for (auto it = std::sregex_iterator(text.begin(), text.end(), bracket);
         it != std::sregex_iterator(); ++it) {
        buttons.push_back(parse_button((*it)[1]));
    }

    std::set<Number> seen{0};
    std::vector<Number> frontier{0};
    for (int presses = 0; presses < 3; ++presses) {
        std::vector<Number> next;
        for (Number value : frontier) {
            for (const auto& push : buttons) {
                const Number result = push(value);
                if (seen.insert(result).second) next.push_back(result);
            }
        }
        frontier.swap(next);
    }
    Number total = 0;
    for (Number value : seen) total = add(total, value);
    std::cout << digits(total) << '\n';
}
