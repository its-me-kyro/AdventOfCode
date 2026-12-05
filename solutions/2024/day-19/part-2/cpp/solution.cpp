// 2024 Day 19 Part 2: Linen Layout
// Original story: https://adventofcode.com/2024/day/19
// Problem: Count all possible constructions.
// Approach: Sum DP counts for each matching prefix rather than Boolean reachability.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
struct Count {
    std::vector<std::uint32_t> d;
    static constexpr std::uint64_t base=1000000000;
    Count()=default;
    explicit Count(std::uint32_t n){if(n)d.push_back(n);}
    bool zero()const{return d.empty();}
    void add(const Count& o){
        const auto n=std::max(d.size(),o.d.size());
        d.resize(n);
        std::uint64_t carry=0;
        for(std::size_t i=0;i<n;++i){
            const std::uint64_t z=d[i]+carry+(i<o.d.size()?o.d[i]:0);
            d[i]=static_cast<std::uint32_t>(z%base);carry=z/base;
        }
        if(carry)d.push_back(static_cast<std::uint32_t>(carry));
    }
    void print()const{
        if(zero()){std::cout<<0;return;}
        std::cout<<d.back();
        for(std::size_t i=d.size()-1;i-->0;)std::cout<<std::setfill('0')<<std::setw(9)<<d[i];
    }
};
struct Node{std::map<char,std::size_t> next;bool end=false;};
std::string strip(std::string s){
    const auto keep=[](unsigned char c){return !std::isspace(c);};
    const auto b=std::find_if(s.begin(),s.end(),keep), e=std::find_if(s.rbegin(),s.rend(),keep).base();
    return b<e?std::string(b,e):std::string{};
}
int main(){
    std::ifstream input("input.txt");
    std::string first,p,s;
    std::getline(input,first);
    std::stringstream parts(first);
    std::vector<Node> trie(1);
    while(std::getline(parts,p,',')){
        p=strip(p);if(p.empty())throw std::runtime_error("empty pattern");
        std::size_t node=0;
        for(char c:p){
            auto [it,inserted]=trie[node].next.emplace(c,trie.size());
            node=it->second;
            if(inserted)trie.emplace_back();
        }
        trie[node].end=true;
    }
    Count result;
    while(std::getline(input,s)){
        s=strip(s);if(s.empty())continue;
        std::vector<Count> ways(s.size()+1);
        ways[0]=Count{1};
        for(std::size_t i=0;i<s.size();++i)if(!ways[i].zero()){
            std::size_t node=0;
            for(std::size_t j=i;j<s.size();++j){
                const auto it=trie[node].next.find(s[j]);if(it==trie[node].next.end())break;
                node=it->second;
                if(trie[node].end)ways[j+1].add(ways[i]);
            }
        }
        if(PART==1){if(!ways.back().zero())result.add(Count{1});}
        else result.add(ways.back());
    }
    result.print();std::cout<<'\n';
}
