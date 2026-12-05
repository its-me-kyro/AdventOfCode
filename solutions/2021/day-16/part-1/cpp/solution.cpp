// 2021 Day 16 Part 1: Packet Decoder
// Original story: https://adventofcode.com/2021/day/16
// Problem: Sum version numbers in binary packet tree.
// Approach: Convert hex to bits, recursively parse literal/operator packets by declared length or count.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using U=std::uint64_t;
constexpr int PART=1;
U add(U a,U b){if(a>std::numeric_limits<U>::max()-b)throw std::overflow_error("Packet sum exceeds uint64_t");return a+b;}
U mult(U a,U b){if(b && a>std::numeric_limits<U>::max()/b)throw std::overflow_error("Packet product exceeds uint64_t");return a*b;}
struct Parser{
    std::string bits;
    std::size_t pos=0;
    unsigned get(unsigned n){
        if(n>bits.size()-pos)throw std::runtime_error("Truncated packet");
        unsigned x=0;while(n--)x=2*x+static_cast<unsigned>(bits[pos++]-'0');return x;
    }
    std::pair<U,U> packet(){
        U v=get(3);const unsigned op=get(3);std::vector<U> a;
        if(op==4){U val=0;bool more;do{more=get(1);auto nibble=get(4);if(PART==2)val=add(mult(val,16),nibble);}while(more);return {v,val};}
        auto child=[&](){auto [w,x]=packet();v=add(v,w);a.push_back(x);};
        if(get(1)){auto n=get(11);while(n--)child();}
        else{
            const auto size=get(15);if(size>bits.size()-pos)throw std::runtime_error("Truncated operator");
            const auto end=pos+size;while(pos<end)child();
            if(pos!=end)throw std::runtime_error("Subpacket exceeds operator length");
        }
        if(a.empty())throw std::runtime_error("Empty operator");
        if(op>=5){
            if(a.size()!=2)throw std::runtime_error("Invalid comparison arity");
            if(PART==1)return {v,0};
            return {v,op==5?a[0]>a[1]:op==6?a[0]<a[1]:a[0]==a[1]};
        }
        if(PART==1)return {v,0};
        if(op==2)return {v,*std::min_element(a.begin(),a.end())};
        if(op==3)return {v,*std::max_element(a.begin(),a.end())};
        U x=op==0?0:1;for(auto y:a)x=op==0?add(x,y):mult(x,y);return {v,x};
    }
};
int main(){
    std::ifstream in("input.txt");std::string raw, extra;
    if(!(in>>raw)||(in>>extra))throw std::runtime_error("Expected one hex token");
    Parser p;
    for(char c:raw){
        unsigned n;
        if(c>='0'&&c<='9')n=c-'0';
        else if(c>='a'&&c<='f')n=c-'a'+10;
        else if(c>='A'&&c<='F')n=c-'A'+10;
        else throw std::runtime_error("Invalid hex digit");
        for(int k=3;k>=0;--k)p.bits.push_back((n>>k&1)?'1':'0');
    }
    const auto [v,x]=p.packet();
    if(p.bits.find('1',p.pos)!=std::string::npos)throw std::runtime_error("Nonzero outer padding");
    std::cout<<(PART==1?v:x)<<'\n';
}
