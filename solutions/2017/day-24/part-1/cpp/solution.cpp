// 2017 Day 24 Part 1: Electromagnetic Moat
// Original story: https://adventofcode.com/2017/day/24
// Problem: Find strongest bridge from port zero.
// Approach: DFS unused indexed components matching open port, accumulating strength.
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
#include <unordered_map>
#include <utility>
#include <vector>

constexpr int PART = 1;
using I=long long;
using Result=std::tuple<I,int,I>;
std::map<I,std::vector<std::pair<I,size_t>>> adj;
std::string used;
std::unordered_map<std::string,Result> memo;
Result search(I p){
    auto key=std::to_string(p)+":"+used;
    auto hit=memo.find(key);if(hit!=memo.end())return hit->second;
    I best=0,weighted=0;int longest=0;
    auto options=adj.find(p);
    if(options!=adj.end()){
        std::set<I> equivalent;
        for(auto [q,i]:options->second){
            if(used[i]=='1'||!equivalent.insert(q).second)continue;
            used[i]='1';auto [s,l,w]=search(q);used[i]='0';
            I cost=p+q;best=std::max(best,s+cost);
            if(l+1>longest||(l+1==longest&&w+cost>weighted)){longest=l+1;weighted=w+cost;}
        }
    }
    Result result{best,longest,weighted};memo.emplace(std::move(key),result);return result;
}
int main(){
    std::ifstream f("input.txt");I a,b;char sep;
    while(f>>a>>sep>>b){
        if(sep!='/'||a<0||b<0||a>1000000000000LL||b>1000000000000LL)throw std::invalid_argument("invalid component");
        size_t i=used.size();used.push_back('0');
        adj[a].emplace_back(b,i);if(a!=b)adj[b].emplace_back(a,i);
    }
    auto [s,l,w]=search(0);std::cout<<(PART==1?s:w)<<'\n';
}
