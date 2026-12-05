// 2018 Day 19 Part 2: Go With The Flow
// Original story: https://adventofcode.com/2018/day/19
// Problem: Run with register zero initialized to one.
// Approach: Recognize divisor-summing loop, verify target initialization and sum divisors in O(sqrt n).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;

#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using L=long long;
struct Op {const char*name;bool a,b;char kind;};
const std::array<Op,16> ops={{{"addr",1,1,'+'},{"addi",1,0,'+'},{"mulr",1,1,'*'},{"muli",1,0,'*'},
    {"banr",1,1,'&'},{"bani",1,0,'&'},{"borr",1,1,'|'},{"bori",1,0,'|'},
    {"setr",1,0,'s'},{"seti",0,0,'s'},{"gtir",0,1,'>'},{"gtri",1,0,'>'},{"gtrr",1,1,'>'},
    {"eqir",0,1,'='},{"eqri",1,0,'='},{"eqrr",1,1,'='}}};
template<std::size_t N>
bool apply(int op,std::array<L,N>&r,L a,L b,L c){
    const auto&f=ops.at(op);
    auto idx=[](L i){return i>=0&&i<static_cast<L>(N);};
    if(!idx(c)||(f.a&&!idx(a))||(f.b&&!idx(b)))return false;
    L x=f.a?r[a]:a,y=f.b?r[b]:b,z=0;
    switch(f.kind){
        case '+':z=x+y;break;case '*':z=x*y;break;case '&':z=x&y;break;
        case '|':z=x|y;break;case 's':z=x;break;case '>':z=x>y;break;case '=':z=x==y;break;
    }
    r[c]=z;return true;
}

#include <optional>
#include <set>
struct Instruction {std::string op;L a,b,c;};
int main(){
    std::ifstream in("input.txt");std::string head;int bound;
    if(!(in>>head>>bound)||head!="#ip"||bound<0||bound>5)throw std::runtime_error("Invalid IP binding");
    std::vector<Instruction> prog;Instruction ins;
    while(in>>ins.op>>ins.a>>ins.b>>ins.c)prog.push_back(ins);
    auto recognize=[&](L s)->std::optional<std::array<int,5>>{
        if(s+15>static_cast<L>(prog.size()))return std::nullopt;
        const L i=prog[s].c,j=prog[s+1].c,w=prog[s+2].c,acc=prog[s+6].c,p=bound;
        const L n=prog[s+3].a==w?prog[s+3].b:prog[s+3].a;
        std::set<L> distinct{i,j,w,n,acc,p};
        if(distinct!=std::set<L>{0,1,2,3,4,5})return std::nullopt;
        const L any=std::numeric_limits<L>::min();
        std::vector<Instruction> match={
            {"seti",1,any,i},{"seti",1,any,j},{"mulr",i,j,w},{"eqrr",w,n,w},
            {"addr",w,p,p},{"addi",p,1,p},{"addr",i,acc,acc},{"addi",j,1,j},
            {"gtrr",j,n,w},{"addr",p,w,p},{"seti",s+1,any,p},{"addi",i,1,i},
            {"gtrr",i,n,w},{"addr",w,p,p},{"seti",s,any,p}};
        for(L k=0;k<15;++k){
            const auto&a=prog[s+k];const auto&b=match[k];
            if(a.op!=b.op||a.c!=b.c)return std::nullopt;
            const bool direct=a.a==b.a&&(b.b==any||a.b==b.b);
            const bool swapped=(b.op=="addr"||b.op=="mulr"||b.op=="eqrr")&&a.a==b.b&&a.b==b.a;
            if(!direct&&!swapped)return std::nullopt;
        }
        return std::array<int,5>{int(i),int(j),int(w),int(n),int(acc)};
    };
    std::vector<std::optional<std::array<int,5>>> fast;
    for(L s=0;s<static_cast<L>(prog.size());++s)fast.push_back(recognize(s));
    std::array<L,6> r{};r[0]=PART==2;
    L pc=0;
    while(pc>=0&&pc<static_cast<L>(prog.size())){
        if(const auto& opt=fast[pc];opt){
            auto [i,j,w,n,acc]=*opt;L target=r[n];
            if(target>0&&target<std::numeric_limits<L>::max()){
                for(L f=1;f<=target/f;++f)if(target%f==0){
                    r[acc]+=f;if(f!=target/f)r[acc]+=target/f;
                }
                r[i]=r[j]=target+1;r[w]=1;r[bound]=pc+14;pc+=15;continue;
            }
        }
        r[bound]=pc;const auto& ins=prog[pc];
        auto it=std::find_if(ops.begin(),ops.end(),[&](const Op&o){return ins.op==o.name;});
        if(it==ops.end()||!apply(static_cast<int>(it-ops.begin()),r,ins.a,ins.b,ins.c))throw std::runtime_error("Invalid instruction");
        pc=r[bound]+1;
    }
    std::cout<<r[0]<<'\n';
}
