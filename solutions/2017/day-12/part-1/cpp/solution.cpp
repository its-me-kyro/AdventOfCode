// 2017 Day 12 Part 1: Digital Plumber
// Original story: https://adventofcode.com/2017/day/12
// Problem: Find size of component containing zero.
// Approach: Build adjacency and BFS from zero.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
int main() {
    std::ifstream f("input.txt"); if(!f) return 1;
    std::unordered_map<long long,std::vector<long long>> edges;
    std::string s;
    while(std::getline(f,s)) {
        const auto arrow=s.find("<->");
        if(arrow==std::string::npos) continue;
        long long v=std::stoll(s.substr(0,arrow)),u;
        edges.try_emplace(v);
        s=s.substr(arrow+3);
        std::replace(s.begin(),s.end(),',',' ');
        std::istringstream in(s);
        while(in>>u) {edges[v].push_back(u);edges[u].push_back(v);}
    }
    std::unordered_set<long long> seen;
    auto walk=[&](long long v){
        seen.insert(v);
        std::vector<long long> work{v};
        while(!work.empty()){
            auto node=work.back();work.pop_back();
            for(auto u:edges.at(node))if(seen.insert(u).second)work.push_back(u);
        }
    };
    std::size_t result=0;
    if(1==1) {
        if(edges.count(0))walk(0);
        result=seen.size();
    } else {
        for(const auto& entry:edges)if(!seen.count(entry.first)){walk(entry.first);++result;}
    }
    std::cout << result << '\n';
}
