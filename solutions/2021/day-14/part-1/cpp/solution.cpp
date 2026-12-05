// 2021 Day 14 Part 1: Extended Polymerization
// Original story: https://adventofcode.com/2021/day/14
// Problem: Find element frequency spread after ten steps.
// Approach: Count adjacent pairs and expand each pair into two; count inserted elements.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

// Exact, nonnegative arithmetic, base 10^9, little-endian limbs.
struct Big {
    static constexpr unsigned long long base=1000000000ULL;
    std::vector<unsigned long long> a;
    Big(unsigned long long n=0){ for(;n;n/=base)a.push_back(n%base); }
    Big& operator+=(const Big& b){
        const auto n=std::max(a.size(),b.a.size());
        a.resize(n);unsigned long long carry=0;
        for(std::size_t i=0;i<n;++i){
            const auto t=a[i]+(i<b.a.size()?b.a[i]:0)+carry;
            a[i]=t%base;carry=t/base;
        }
        if(carry)a.push_back(carry);
        return *this;
    }
    bool operator<(const Big& b) const {
        if(a.size()!=b.a.size())return a.size()<b.a.size();
        return std::lexicographical_compare(a.rbegin(),a.rend(),b.a.rbegin(),b.a.rend());
    }
    Big operator-(const Big& b) const {
        if(*this<b)throw std::logic_error("negative arbitrary precision result");
        Big r=*this;unsigned long long borrow=0;
        for(std::size_t i=0;i<a.size();++i){
            const auto sub=(i<b.a.size()?b.a[i]:0)+borrow;
            borrow=(r.a[i]<sub);
            r.a[i]=r.a[i]+(borrow?base:0)-sub;
        }
        while(!r.a.empty()&&!r.a.back())r.a.pop_back();
        return r;
    }
    std::string str() const {
        if(a.empty())return "0";
        auto s=std::to_string(a.back());
        for(auto i=a.rbegin()+1;i!=a.rend();++i){
            auto p=std::to_string(*i);s+=std::string(9-p.size(),'0')+p;
        }
        return s;
    }
};

int main(){
    constexpr int part=1;
    std::ifstream f("input.txt");
    if(!f)throw std::runtime_error("Cannot open input.txt");
    std::string polymer;
    std::map<std::string,char> rules;
    const std::regex letters("[A-Z]+"),rule("([A-Z]{2})[ \t]*->[ \t]*([A-Z])");
    for(std::string s;std::getline(f,s);){
        if(!s.empty()&&s.back()=='\r')s.pop_back();
        if(s.empty())continue;
        if(polymer.empty()){
            if(!std::regex_match(s,letters))throw std::runtime_error("Expected a polymer template");
            polymer=s;
        }else{
            std::smatch m;
            if(!std::regex_match(s,m,rule))throw std::runtime_error("Invalid insertion rule");
            const auto k=m[1].str();
            const char c=m[2].str()[0];
            if(rules.count(k)&&rules.at(k)!=c)throw std::runtime_error("Conflicting insertion rule");
            rules[k]=c;
        }
    }
    if(polymer.empty())throw std::runtime_error("Empty polymer template");
    std::map<std::string,Big> pairs;
    std::map<char,Big> chars;
    for(std::size_t i=0;i<polymer.size();++i){
        chars[polymer[i]]+=Big(1);
        if(i)pairs[polymer.substr(i-1,2)]+=Big(1);
    }
    for(int i=0;i<(part==1?10:40);++i){
        std::map<std::string,Big> next;
        for(const auto& [pair,n]:pairs){
            const auto r=rules.find(pair);
            if(r==rules.end()){next[pair]+=n;continue;}
            const char c=r->second;
            chars[c]+=n;
            next[std::string{pair[0],c}]+=n;
            next[std::string{c,pair[1]}]+=n;
        }
        pairs=std::move(next);
    }
    const auto compare=[](const auto& a,const auto& b){return a.second<b.second;};
    const auto [minimum,maximum]=std::minmax_element(chars.begin(),chars.end(),compare);
    std::cout<<(maximum->second-minimum->second).str()<<'\n';
}
