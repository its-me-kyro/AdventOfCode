// 2016 Day 12 Part 1: Leonardo's Monorail
// Original story: https://adventofcode.com/2016/day/12
// Problem: Run assembunny and return register a.
// Approach: Interpret cpy inc dec jnz with register/immediate operands.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr int PART = 1;
int reg(const std::string& x) {
    if (x.size()==1 && x[0]>='a' && x[0]<='d') return x[0]-'a';
    return -1;
}
struct Instruction { std::string op,x,y; };
int main() {
    std::ifstream in("input.txt");
    if (!in) throw std::runtime_error("Cannot open input.txt");
    std::vector<Instruction> instructions;
    for (std::string line;std::getline(in,line);) {
        std::istringstream row(line);
        Instruction ins;
        if (row>>ins.op) { row>>ins.x>>ins.y; instructions.push_back(ins); }
    }
    std::array<long long,4> r{0,0,PART==2?1:0,0};
    const auto value=[&r](const std::string& x)->long long { int index=reg(x); return index<0?std::stoll(x):r[index]; };
    long long pc=0, size=static_cast<long long>(instructions.size());
    while (pc>=0 && pc<size) {
        const auto& ins=instructions[pc];
        if (ins.op=="cpy") {
            int dst=reg(ins.y); if (dst<0) throw std::runtime_error("Unknown destination register");
            r[dst]=value(ins.x);
        } else if (ins.op=="inc" || ins.op=="dec") {
            int dst=reg(ins.x); if (dst<0) throw std::runtime_error("Unknown register");
            r[dst]+=ins.op=="inc"?1:-1;
        } else if (ins.op=="jnz") {
            if (value(ins.x)!=0) {
                long long offset=value(ins.y);
                if (offset < -pc || offset >= size-pc) break;
                pc+=offset; continue;
            }
        } else throw std::runtime_error("Unknown instruction "+ins.op);
        ++pc;
    }
    std::cout<<r[0]<<'\n';
}
