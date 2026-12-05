// 2021 Day 10 Part 2: Syntax Scoring
// Original story: https://adventofcode.com/2021/day/10
// Problem: Find median completion score for incomplete lines.
// Approach: For uncorrupted incomplete stack, fold missing closers with score*5+value.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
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
    constexpr int part=2;
    const std::string opening="([{<",closing=")]}>";
    const unsigned penalty[]{3,57,1197,25137};
    Big corruption;
    std::vector<Big> scores;
    std::ifstream f("input.txt");
    if(!f)throw std::runtime_error("Cannot open input.txt");
    for(std::string line;std::getline(f,line);){
        std::vector<std::size_t> stack;
        bool corrupted=false;
        for(char c:line){
            if(c=='\r'||c==' '||c=='\t')continue;
            const auto i=opening.find(c);
            if(i!=std::string::npos){stack.push_back(i);continue;}
            const auto j=closing.find(c);
            if(j==std::string::npos)throw std::runtime_error("Unexpected bracket");
            if(stack.empty()||stack.back()!=j){corruption+=Big(penalty[j]);corrupted=true;break;}
            stack.pop_back();
        }
        if(!corrupted&&!stack.empty()){
            Big score;
            for(auto i=stack.rbegin();i!=stack.rend();++i){
                const Big old=score;
                for(int k=0;k<4;++k)score+=old;
                score+=Big(*i+1);
            }
            scores.push_back(score);
        }
    }
    if(part==1)std::cout<<corruption.str()<<'\n';
    else {
        if(scores.empty())throw std::runtime_error("No incomplete lines");
        std::sort(scores.begin(),scores.end());
        std::cout<<scores[scores.size()/2].str()<<'\n';
    }
}
