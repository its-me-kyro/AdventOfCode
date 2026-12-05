// 2017 Day 23 Part 2: Coprocessor Conflagration
// Original story: https://adventofcode.com/2017/day/23
// Problem: Find h with a=1.
// Approach: Analyze assembly as counting composites in arithmetic progression; verify constants from input.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <charconv>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

constexpr int PART = 2;
using I=long long;
using Instr=std::array<std::string,3>;
std::optional<I> literal(const std::string& s){
    I v=0;
    auto end=s.data()+s.size();
    auto p=std::from_chars(s.data(),end,v);
    if(p.ec==std::errc::result_out_of_range)throw std::out_of_range("integer literal outside signed 64-bit range");
    return p.ec==std::errc()&&p.ptr==end?std::optional<I>(v):std::nullopt;
}
std::optional<I> optimized(const std::vector<Instr>& code){
    if(code.size()!=32 || code[30][0]!="sub" || code[30][1]!="b")return std::nullopt;
    auto v=literal(code[30][2]);
    if(!v || *v>=0 || *v==std::numeric_limits<I>::min())return std::nullopt;
    std::vector<Instr> tail={
        {"set","f","1"},{"set","d","2"},{"set","e","2"},{"set","g","d"},
        {"mul","g","e"},{"sub","g","b"},{"jnz","g","2"},{"set","f","0"},
        {"sub","e","-1"},{"set","g","e"},{"sub","g","b"},{"jnz","g","-8"},
        {"sub","d","-1"},{"set","g","d"},{"sub","g","b"},{"jnz","g","-13"},
        {"jnz","f","2"},{"sub","h","-1"},{"set","g","b"},{"sub","g","c"},
        {"jnz","g","2"},{"jnz","1","3"},{"sub","b",code[30][2]},{"jnz","1","-23"}
    };
    return std::vector<Instr>(code.begin()+8,code.end())==tail?std::optional<I>(-*v):std::nullopt;
}
bool composite(I b){for(I d=2;d<=b/d;++d)if(b%d==0)return true;return false;}
I add(I a,I b){
    if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))
        throw std::overflow_error("register addition overflow");
    return a+b;
}
I sub(I a,I b){
    if((b>0&&a<std::numeric_limits<I>::min()+b)||(b<0&&a>std::numeric_limits<I>::max()+b))
        throw std::overflow_error("register subtraction overflow");
    return a-b;
}
I product(I a,I b){
    if(a!=0&&b!=0){
        bool overflow=a>0?(b>0?a>std::numeric_limits<I>::max()/b:b<std::numeric_limits<I>::min()/a)
                         :(b>0?a<std::numeric_limits<I>::min()/b:b<std::numeric_limits<I>::max()/a);
        if(overflow)throw std::overflow_error("register multiplication overflow");
    }
    return a*b;
}
int main(){
    std::ifstream f("input.txt");std::vector<Instr> code;Instr i;
    while(f>>i[0]>>i[1]>>i[2])code.push_back(i);
    std::map<std::string,I> regs{{"a",PART==2?1:0}};
    auto val=[&](const std::string& x){auto n=literal(x);return n?*n:regs[x];};
    I pc=0,mul=0;
    auto step=PART==2?optimized(code):std::nullopt;
    while(pc>=0&&static_cast<size_t>(pc)<code.size()){
        if(pc==8&&step&&regs["b"]>=3&&regs["c"]>=regs["b"]&&(regs["c"]-regs["b"])%*step==0){
            for(I b=regs["b"];;b+=*step){
                if(composite(b))regs["h"]=add(regs["h"],1);
                if(b==regs["c"])break;
            }
            break;
        }
        auto& [op,x,y]=code[static_cast<size_t>(pc)];
        if(op=="set")regs[x]=val(y);
        else if(op=="sub")regs[x]=sub(val(x),val(y));
        else if(op=="mul"){regs[x]=product(val(x),val(y));mul=add(mul,1);}
        else if(op=="jnz"){if(val(x)!=0){pc=add(pc,val(y));continue;}}
        else throw std::invalid_argument("unknown instruction");
        ++pc;
    }
    std::cout<<(PART==1?mul:regs["h"])<<'\n';
}
