// 2015 Day 23 Part 1: Opening the Turing Lock
// Original story: https://adventofcode.com/2015/day/23
// Problem: Run a two-register assembly program starting at zero.
// Approach: Interpret hlf tpl inc jmp jie jio with a program counter and return b.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Base 10^9 limbs keep even large nonnegative register values exact.
struct Register {
    static constexpr uint64_t base = 1000000000;
    std::vector<uint32_t> digits;
    explicit Register(uint32_t x) : digits{x} {}
    void times_three_or_increment(bool triple) {
        uint64_t carry = triple ? 0 : 1;
        for (auto& x : digits) {
            carry += uint64_t(x) * (triple ? 3 : 1);
            x = uint32_t(carry % base);
            carry /= base;
        }
        if (carry) digits.push_back(uint32_t(carry));
    }
    void half() {
        uint64_t carry = 0;
        for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
            uint64_t value = carry * base + *it;
            *it = uint32_t(value / 2);
            carry = value % 2;
        }
        if (digits.size() > 1 && digits.back() == 0) digits.pop_back();
    }
    bool even() const { return digits[0] % 2 == 0; }
    bool one() const { return digits.size() == 1 && digits[0] == 1; }
    void print() const {
        std::cout << digits.back();
        for (auto it = digits.rbegin()+1; it != digits.rend(); ++it)
            std::cout << std::setw(9) << std::setfill('0') << *it;
        std::cout << '\n';
    }
};
struct Instruction { std::string op; char target = 'a'; long long offset = 0; };
int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("missing input.txt");
    std::vector<Instruction> program;
    for (std::string line; std::getline(input,line); ) {
        line.erase(std::remove(line.begin(),line.end(),','),line.end());
        std::istringstream parser(line);
        Instruction instruction;
        if (!(parser >> instruction.op)) continue;
        if (instruction.op == "jmp") parser >> instruction.offset;
        else {
            parser >> instruction.target;
            if (instruction.op == "jie" || instruction.op == "jio") parser >> instruction.offset;
            if (instruction.target != 'a' && instruction.target != 'b')
                throw std::runtime_error("unknown register");
        }
        if (!parser) throw std::runtime_error("incomplete instruction");
        program.push_back(instruction);
    }
    Register registers[] = {Register(0), Register(0)};
    for (long long ip = 0; 0 <= ip && size_t(ip) < program.size();) {
        const auto& instruction = program[size_t(ip)];
        const auto& op = instruction.op;
        auto& r = registers[instruction.target-'a'];
        long long step = 1;
        if (op == "jmp") step = instruction.offset;
        else if (op == "jie") step = r.even() ? instruction.offset : 1;
        else if (op == "jio") step = r.one() ? instruction.offset : 1;
        else if (op == "hlf") r.half();
        else if (op == "tpl" || op == "inc") r.times_three_or_increment(op == "tpl");
        else throw std::runtime_error("unknown opcode: " + op);
        ip += step;
    }
    registers[1].print();
}
