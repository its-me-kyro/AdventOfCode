// 2026 Day 5 Part 2: Rhythmic Factory
// Original story: https://adventofcode.com/2026/day/5
// Problem: Sum every display value reachable from zero with unlimited button presses, provided the display never exceeds four decimal digits.
// Approach: Run breadth-first search over display values 0 through 9999. Ignore transitions that would overflow and enqueue each reachable value only once.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.8

#include <array>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

constexpr int limit = 10000;

// All values that cannot be displayed may share the same sentinel.
int bounded_decimal(const std::string& text) {
    int value = 0;
    for (char c : text) {
        value = 10 * value + c - '0';
        if (value >= limit) return limit;
    }
    return value;
}

struct Button {
    enum Kind { append, multiply, divide, replace, octal, backspace } kind;
    std::string from, to;
    int operand = 0;

    explicit Button(const std::string& label) {
        auto arrow = label.find("->");
        if (label == "oct") kind = octal;
        else if (label == "bksp") kind = backspace;
        else if (label[0] == '*' || label[0] == '/') {
            kind = label[0] == '*' ? multiply : divide;
            operand = bounded_decimal(label.substr(1));
        } else if (arrow != std::string::npos) {
            kind = replace;
            from = label.substr(0, arrow);
            to = label.substr(arrow + 2);
        } else {
            kind = append;
            to = label;
        }
    }

    int press(int value) const {
        switch (kind) {
        case multiply: return value * operand;
        case divide: return value / operand;
        case backspace: return value / 10;
        case octal: {
            std::ostringstream digits;
            digits << std::oct << value;
            return bounded_decimal(digits.str());
        }
        case append: return bounded_decimal(std::to_string(value) + to);
        case replace: {
            const std::string digits = std::to_string(value);
            std::string rewritten;
            for (std::size_t i = 0; i < digits.size();) {
                if (digits.compare(i, from.size(), from) == 0) {
                    rewritten += to;
                    i += from.size();
                } else {
                    rewritten += digits[i++];
                }
            }
            return bounded_decimal(rewritten);
        }
        }
        return limit;
    }
};

int main() {
    std::ifstream file("input.txt");
    if (!file) return 1;
    const std::string input((std::istreambuf_iterator<char>(file)), {});
    std::vector<Button> buttons;
    for (auto open = input.find('['); open != std::string::npos;) {
        const auto close = input.find(']', open + 1);
        if (close == std::string::npos) break;
        buttons.emplace_back(input.substr(open + 1, close - open - 1));
        open = input.find('[', close + 1);
    }

    std::array<bool, limit> seen{};
    seen[0] = true;
    std::vector<int> queue{0};
    int total = 0;
    for (std::size_t head = 0; head < queue.size(); ++head) {
        const int value = queue[head];
        for (const auto& button : buttons) {
            const int next = button.press(value);
            if (next < limit && !seen[next]) {
                seen[next] = true;
                queue.push_back(next);
                total += next;
            }
        }
    }
    std::cout << total << '\n';
}
