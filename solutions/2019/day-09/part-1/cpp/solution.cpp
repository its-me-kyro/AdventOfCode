// 2019 Day 9 Part 1: Sensor Boost
// Original story: https://adventofcode.com/2019/day/9
// Problem: Run relative-base Intcode with input one.
// Approach: Implement sparse memory, relative mode and base adjustment opcode 9.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>
using Int = std::int64_t;

Int add(Int a,Int b) {
    constexpr auto lo=std::numeric_limits<Int>::min(), hi=std::numeric_limits<Int>::max();
    if((b>0&&a>hi-b)||(b<0&&a<lo-b)) throw std::overflow_error("Intcode addition overflow");
    return a+b;
}
Int multiply(Int a,Int b) {
    constexpr auto lo=std::numeric_limits<Int>::min(), hi=std::numeric_limits<Int>::max();
    if((a>0&&((b>0&&a>hi/b)||(b<0&&b<lo/a))) ||
       (a<0&&((b>0&&a<lo/b)||(b<0&&a<hi/b))))
        throw std::overflow_error("Intcode multiplication overflow");
    return a*b;
}

enum class State { output, blocked, halt };
struct Event { State state; Int value=0; };
struct Intcode {
    std::map<Int,Int> mem;
    std::deque<Int> input;
    Int pc=0,relative=0;
    bool halted=false;
    explicit Intcode(const std::vector<Int>& src,std::deque<Int> in={}) : input(std::move(in)) {
        for(std::size_t i=0;i<src.size();++i) mem[static_cast<Int>(i)]=src[i];
    }
    Int get(Int address) const {
        if(address<0) throw std::runtime_error("negative memory address");
        const auto i=mem.find(address);
        return i==mem.end()?0:i->second;
    }
    Event resume() {
        if(halted) return {State::halt};
        for(;;) {
            const Int ins=get(pc), op=ins%100;
            if(ins<0) throw std::runtime_error("negative instruction");
            const auto parameter=[&](int n,bool write=false) {
                static constexpr std::array<Int,4> divisor{1,100,1000,10000};
                const Int mode=ins/divisor[n]%10;
                const Int value=get(add(pc,n));
                if(mode==1&&!write) return value;
                if(mode!=0&&mode!=2) throw std::runtime_error("invalid parameter mode");
                const Int address=mode==2?add(value,relative):value;
                if(address<0) throw std::runtime_error("negative memory address");
                return write?address:get(address);
            };
            switch(op) {
                case 1: case 2: case 7: case 8: {
                    const Int a=parameter(1),b=parameter(2), dest=parameter(3,true);
                    mem[dest]=op==1?add(a,b):op==2?multiply(a,b):op==7?Int(a<b):Int(a==b);
                    pc=add(pc,4);break;
                }
                case 3: {
                    const Int dest=parameter(1,true);
                    if(input.empty()) return {State::blocked};
                    mem[dest]=input.front();input.pop_front();pc=add(pc,2);break;
                }
                case 4: {
                    const Int value=parameter(1);pc=add(pc,2);return {State::output,value};
                }
                case 5: case 6: {
                    const auto condition=parameter(1), target=parameter(2);
                    pc=((condition!=0)==(op==5))?target:add(pc,3);break;
                }
                case 9: relative=add(relative,parameter(1));pc=add(pc,2);break;
                case 99: halted=true;return {State::halt};
                default: throw std::runtime_error("unknown opcode");
            }
        }
    }
};

std::vector<Int> run(const std::vector<Int>& source,std::deque<Int> in) {
    Intcode vm(source,std::move(in));
    std::vector<Int> output;
    for(;;) {
        const auto e=vm.resume();
        if(e.state==State::halt) return output;
        if(e.state==State::blocked) throw std::runtime_error("program requested additional input");
        output.push_back(e.value);
    }
}

std::vector<Int> load() {
    std::ifstream in("input.txt");
    if(!in) throw std::runtime_error("cannot read input.txt");
    std::vector<Int> result;
    std::string token;
    while(std::getline(in,token,',')) result.push_back(std::stoll(token));
    return result;
}

int main() {
    const auto answers=run(load(),{1});
    if(answers.empty()) throw std::runtime_error("missing diagnostic output");
    for(std::size_t i=0;i<answers.size();++i) { if(i) std::cout<<','; std::cout<<answers[i]; }
    std::cout<<'\n';
}
