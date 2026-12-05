// 2021 Day 12 Part 1: Passage Pathing
// Original story: https://adventofcode.com/2021/day/12
// Problem: Count start-to-end paths visiting small caves at most once.
// Approach: DFS with small-cave visited mask; memoize states if graph has finite paths.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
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
    std::map<std::string,int> id;
    std::vector<std::set<int>> caves;
    std::vector<int> small;
    int small_count=0;
    const auto node=[&](const std::string& s){
        const auto it=id.find(s);
        if(it!=id.end())return it->second;
        const int n=static_cast<int>(caves.size());
        id[s]=n;caves.emplace_back();
        const bool lower=std::all_of(s.begin(),s.end(),[](char c){return 'a'<=c&&c<='z';});
        small.push_back(lower?small_count++:-1);
        return n;
    };
    for(std::string s;std::getline(f,s);){
        if(!s.empty()&&s.back()=='\r')s.pop_back();
        if(s.empty())continue;
        const auto k=s.find('-');
        if(k==std::string::npos||!k||k+1==s.size()||s.find('-',k+1)!=std::string::npos)
            throw std::runtime_error("Malformed cave edge");
        const int a=node(s.substr(0,k)),b=node(s.substr(k+1));
        caves[a].insert(b);caves[b].insert(a);
    }
    if(!id.count("start")||!id.count("end")){std::cout<<0<<'\n';return 0;}
    const int start=id.at("start"),end=id.at("end");
    // Each byte identifies whether its particular small cave has been visited.
    using State=std::tuple<int,std::string,bool>;
    std::string initial_mask(static_cast<std::size_t>(small_count),'0');
    initial_mask[small[start]]='1';
    std::vector<State> states{{start,initial_mask,part==1}};
    std::map<State,std::size_t> ids{{states[0],0}};
    std::vector<std::vector<std::size_t>> edges,reverse(1);
    std::vector<std::size_t> ends;
    for(std::size_t i=0;i<states.size();++i){
        const auto [n,mask,used]=states[i]; // Copy: discovery may reallocate states.
        edges.emplace_back();
        if(n==end){ends.push_back(i);continue;}
        for(int to:caves[n]){
            if(to==start)continue;
            auto next=mask;
            const int bit=small[to];
            const bool repeated=bit>=0&&mask[bit]=='1';
            if(used&&repeated)continue;
            if(bit>=0)next[bit]='1';
            const State s{to,next,used||repeated};
            const auto placed=ids.emplace(s,states.size());
            if(placed.second){states.push_back(s);reverse.emplace_back();}
            const auto j=placed.first->second;
            edges[i].push_back(j);reverse[j].push_back(i);
        }
    }
    auto scan=ends;
    std::vector<bool> live(states.size());
    for(auto i:ends)live[i]=true;
    for(std::size_t p=0;p<scan.size();++p)
        for(auto j:reverse[scan[p]])if(!live[j]){live[j]=true;scan.push_back(j);}
    if(!live[0]){std::cout<<0<<'\n';return 0;}
    std::vector<std::size_t> waits(states.size());
    std::vector<Big> counts(states.size());
    for(auto i:scan)for(auto j:edges[i])if(live[j])++waits[i];
    for(auto i:ends)counts[i]=Big(1);
    auto queue=ends;
    for(std::size_t p=0;p<queue.size();++p){
        const auto j=queue[p];
        for(auto i:reverse[j])if(live[i]){
            counts[i]+=counts[j];
            if(--waits[i]==0)queue.push_back(i);
        }
    }
    std::cout<<(queue.size()==scan.size()?counts[0].str():"infinite")<<'\n';
}
