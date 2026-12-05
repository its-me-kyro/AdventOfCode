// 2021 Day 18 Part 1: Snailfish
// Original story: https://adventofcode.com/2021/day/18
// Problem: Find magnitude of sum of nested pair numbers.
// Approach: Represent leaves with depth; add by increasing depth, repeatedly explode leftmost deep pair then split, reduce magnitude.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using U=std::uint64_t;
using Number=std::vector<std::pair<U,int>>;
constexpr int PART=1;
U add64(U a,U b){
    if(a>std::numeric_limits<U>::max()-b)throw std::overflow_error("Snailfish sum exceeds uint64_t");
    return a+b;
}
U mul64(U a,U b){
    if(b&&a>std::numeric_limits<U>::max()/b)throw std::overflow_error("Magnitude exceeds uint64_t");
    return a*b;
}
struct Parser {
    const std::string& s;std::size_t i=0;
    void ws(){while(i<s.size()&&std::isspace(static_cast<unsigned char>(s[i])))++i;}
    void take(char c){ws();if(i==s.size()||s[i++]!=c)throw std::runtime_error("Invalid pair");}
    void parse(Number& a,int d){
        ws();if(i<s.size()&&s[i]=='['){++i;parse(a,d+1);take(',');parse(a,d+1);take(']');return;}
        if(i==s.size()||s[i]<'0'||s[i]>'9')throw std::runtime_error("Invalid regular number");
        U v=0;
        do{v=add64(mul64(v,10),static_cast<U>(s[i++]-'0'));}
        while(i<s.size()&&s[i]>='0'&&s[i]<='9');
        a.emplace_back(v,d);
    }
};
Number sum(Number a,const Number& b){
    a.insert(a.end(),b.begin(),b.end());
    for(auto& x:a)++x.second;
    for(;;){
        bool changed=false;
        for(std::size_t i=0;i+1<a.size();++i){
            const auto [v,d]=a[i];
            if(d<=4||d!=a[i+1].second)continue;
            if(i)a[i-1].first=add64(a[i-1].first,v);
            if(i+2<a.size())a[i+2].first=add64(a[i+2].first,a[i+1].first);
            a[i]={0,d-1};
            a.erase(a.begin()+static_cast<std::ptrdiff_t>(i+1));
            changed=true;break;
        }
        if(changed)continue;
        for(std::size_t i=0;i<a.size();++i){
            const auto [v,d]=a[i];
            if(v<10)continue;
            a[i]={v/2,d+1};
            a.emplace(a.begin()+static_cast<std::ptrdiff_t>(i+1),v/2+v%2,d+1);
            changed=true;break;
        }
        if(!changed)return a;
    }
}
U magnitude(const Number& a){
    Number stack;
    for(auto [v,d]:a){
        while(!stack.empty()&&stack.back().second==d){
            v=add64(mul64(3,stack.back().first),mul64(2,v));
            stack.pop_back();--d;
        }
        stack.emplace_back(v,d);
    }
    if(stack.size()!=1||stack.front().second!=0)throw std::runtime_error("Invalid pair tree");
    return stack.front().first;
}
int main(){
    std::ifstream in("input.txt");std::vector<Number> nums;
    for(std::string s;std::getline(in,s);){
        Parser p{s};p.ws();if(p.i==s.size())continue;
        Number a;p.parse(a,0);p.ws();
        if(p.i!=s.size())throw std::runtime_error("Trailing tokens after pair");
        nums.push_back(std::move(a));
    }
    if(nums.empty()||(PART==2&&nums.size()<2))throw std::runtime_error("Not enough numbers");
    if(PART==1){
        Number total=nums.front();
        for(std::size_t i=1;i<nums.size();i++)total=sum(std::move(total),nums[i]);
        std::cout<<magnitude(total)<<'\n';
    }else{
        U best=0;
        for(std::size_t i=0;i<nums.size();i++)for(std::size_t j=0;j<nums.size();j++)if(i!=j)
            best=std::max(best,magnitude(sum(nums[i],nums[j])));
        std::cout<<best<<'\n';
    }
}
