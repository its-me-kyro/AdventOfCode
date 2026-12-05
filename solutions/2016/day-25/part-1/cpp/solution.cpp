// 2016 Day 25 Part 1: Clock Signal
// Original story: https://adventofcode.com/2016/day/25
// Problem: Find smallest a that outputs alternating zero and one indefinitely.
// Approach: Interpret assembunny including out; reject wrong output and detect repeated machine state with alternating phase.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
#include <limits>
#include <stdexcept>

using Num=long long;
using Inst=std::vector<std::string>;
using Program=std::vector<Inst>;

int reg_id(const std::string& s) { return s.size()==1 && s[0]>='a' && s[0]<='d' ? s[0]-'a' : -1; }

Num safe_add(Num a,Num b) {
    if((b>0 && a>std::numeric_limits<Num>::max()-b) || (b<0 && a<std::numeric_limits<Num>::min()-b))
        throw std::overflow_error("VM value exceeds signed 64-bit range");
    return a+b;
}

Num run(Program code,Num initial,bool clock=false) {
    std::array<Num,4> r{initial,0,0,0};
    Num pc=0,phase=0,emitted=0;
    bool mutable_code=false;
    for(const auto& inst:code) if(inst[0]=="tgl") mutable_code=true;
    using State=std::tuple<Num,Num,std::array<Num,4>,std::string>;
    std::map<State,Num> seen;
    const auto val=[&](const std::string& s)->Num {
        const int i=reg_id(s); return i>=0?r[i]:std::stoll(s);
    };
    const auto n=static_cast<Num>(code.size());
    while(pc>=0 && pc<n) {
        if(clock) {
            std::string signature;
            if(mutable_code) for(const auto& inst:code) signature+=inst[0]+',';
            const auto [it,fresh]=seen.emplace(State{pc,phase,r,std::move(signature)},emitted);
            if(!fresh) return emitted>it->second;
        }
        // Fold only live, non-aliased loops with positive descending counters.
        if(pc+5<n) {
            const auto &a=code[pc],&b=code[pc+1],&c=code[pc+2],&d=code[pc+3],&e=code[pc+4],&f=code[pc+5];
            if(a.size()==3&&b.size()==2&&c.size()==2&&d.size()==3&&e.size()==2&&f.size()==3
               &&a[0]=="cpy"&&b[0]=="inc"&&c[0]=="dec"&&d[0]=="jnz"&&e[0]=="dec"&&f[0]=="jnz"
               &&a[2]==c[1]&&c[1]==d[1]&&e[1]==f[1]&&d[2]=="-2"&&f[2]=="-5") {
                const int acc=reg_id(b[1]),tmp=reg_id(a[2]),outer=reg_id(e[1]),src=reg_id(a[1]);
                if(acc>=0&&tmp>=0&&outer>=0&&acc!=tmp&&acc!=outer&&tmp!=outer&&src!=acc&&src!=tmp&&src!=outer) {
                    const auto x=val(a[1]);
                    if(x>0&&r[outer]>0) {
                        if(x>std::numeric_limits<Num>::max()/r[outer])
                            throw std::overflow_error("VM product exceeds signed 64-bit range");
                        r[acc]=safe_add(r[acc],x*r[outer]); r[tmp]=r[outer]=0;
                        pc+=6;continue;
                    }
                }
            }
        }
        if(pc+2<n) {
            const auto &a=code[pc],&b=code[pc+1],&c=code[pc+2];
            if(a.size()==2&&b.size()==2&&c.size()==3&&a[0]=="inc"&&b[0]=="dec"&&c[0]=="jnz"&&c[1]==b[1]&&c[2]=="-2") {
                const int acc=reg_id(a[1]),tmp=reg_id(b[1]);
                if(acc>=0&&tmp>=0&&acc!=tmp&&r[tmp]>0) {
                    r[acc]=safe_add(r[acc],r[tmp]);r[tmp]=0;pc+=3;continue;
                }
            }
        }
        // Copy the opcode: a zero-displacement toggle can modify this instruction itself.
        const auto op=code[pc][0];
        const auto& x=code[pc][1];
        const int i=reg_id(x);
        if(op=="cpy") {
            if(const int j=reg_id(code[pc][2]);j>=0) r[j]=val(x);
        } else if(op=="inc"&&i>=0) r[i]=safe_add(r[i],1);
        else if(op=="dec"&&i>=0) r[i]=safe_add(r[i],-1);
        else if(op=="jnz"&&val(x)!=0) { pc=safe_add(pc,val(code[pc][2]));continue; }
        else if(op=="tgl") {
            const Num target=safe_add(pc,val(x));
            if(target>=0&&target<n) {
                auto& inst=code[target];
                inst[0]=inst.size()==2?(inst[0]=="inc"?"dec":"inc"):(inst[0]=="jnz"?"cpy":"jnz");
            }
        } else if(op=="out"&&clock) {
            if(val(x)!=phase) return false;
            phase^=1;++emitted;
        }
        ++pc;
    }
    return clock?0:r[0];
}
int main() {
    std::ifstream input("input.txt");std::string line,word;Program code;
    while(std::getline(input,line)) {
        std::istringstream tokens(line);Inst inst;
        while(tokens>>word) inst.push_back(word);
        if(!inst.empty()) code.push_back(std::move(inst));
    }
    for(Num a=1;;a=safe_add(a,1)) if(run(code,a,true)) {std::cout<<a<<'\n';break;}
}
