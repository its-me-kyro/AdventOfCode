// 2019 Day 6 Part 1: Universal Orbit Map
// Original story: https://adventofcode.com/2019/day/6
// Problem: Count direct and indirect orbits.
// Approach: Build child-to-parent map and memoize depth from COM.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr bool transfer=false;

#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    if(!in) throw std::runtime_error("cannot read input.txt");
    std::map<std::string,std::string> parent;
    std::map<std::string,std::vector<std::string>> edges;
    for(std::string line;std::getline(in,line);){
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        if(line.empty()) continue;
        const auto sep=line.find(')');
        if(sep==0||sep==std::string::npos||sep+1==line.size()||line.find(')',sep+1)!=std::string::npos) throw std::runtime_error("invalid orbit link");
        const auto a=line.substr(0,sep),b=line.substr(sep+1);
        if(a==b||b=="COM"||parent.count(b)) throw std::runtime_error("invalid orbit link");
        parent[b]=a;edges[a].push_back(b);edges[b].push_back(a);
    }
    const auto distances=[&](const std::string& start){
        std::map<std::string,long long> dist{{start,0}};
        std::deque<std::string> todo{start};
        while(!todo.empty()){
            const auto a=todo.front();todo.pop_front();
            const auto it=edges.find(a);
            if(it==edges.end()) continue;
            for(const auto& b:it->second) if(dist.emplace(b,dist[a]+1).second) todo.push_back(b);
        }
        return dist;
    };
    const auto dist=distances("COM");
    if(dist.size()!=parent.size()+1) throw std::runtime_error("orbits not connected to COM");
    if(!transfer){
        long long result=0;
        for(const auto& [name,d]:dist) result+=d;
        std::cout<<result<<'\n';
    } else std::cout<<distances(parent.at("YOU")).at(parent.at("SAN"))<<'\n';
}
