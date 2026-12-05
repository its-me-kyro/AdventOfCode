// 2023 Day 25 Part 1: Snowverload
// Original story: https://adventofcode.com/2023/day/25
// Problem: Find product of component sizes after cutting three edges.
// Approach: Use Stoer-Wagner global min-cut or repeated max-flow; verify cut size three.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

int main(){
    std::ifstream in("input.txt");if(!in)throw std::runtime_error("cannot read input.txt");
    std::map<std::string,int> ids;std::vector<std::pair<std::string,std::string>> edges;std::string line;
    while(std::getline(in,line)){
        if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
        auto colon=line.find(':');if(colon==std::string::npos)throw std::runtime_error("missing ':'");
        std::istringstream left(line.substr(0,colon)),right(line.substr(colon+1));std::string a,b;
        if(!(left>>a))throw std::runtime_error("missing component name");
        ids.emplace(a,0);
        while(right>>b){ids.emplace(b,0);if(a!=b)edges.emplace_back(a,b);}
    }
    int n=0;for(auto& kv:ids)kv.second=n++;
    if(n<2)throw std::runtime_error("graph needs at least two vertices");
    std::vector<std::unordered_map<int,int>> adj(n);std::set<int> alive;
    std::vector<int> group(n,1);
    for(int i=0;i<n;++i)alive.insert(i);
    for(const auto& edge:edges){int a=ids.at(edge.first),b=ids.at(edge.second);adj[a][b]=adj[b][a]=1;}
    int best=std::numeric_limits<int>::max();long long product=0;
    while(alive.size()>1){
        std::vector<int> weight(n);std::vector<bool> used(n);
        std::priority_queue<std::pair<int,int>> heap;
        heap.emplace(0,-*alive.begin());int prev=-1,chosen=-1,cut=0;
        for(std::size_t taken=0;taken<alive.size();){
            if(heap.empty())throw std::runtime_error("expected a connected graph");
            const auto item=heap.top();heap.pop();const int node=-item.second;
            if(used[node]||weight[node]!=item.first)continue;
            prev=chosen;chosen=node;cut=item.first;used[node]=true;++taken;
            for(const auto& edge:adj[node])if(!used[edge.first])heap.emplace(weight[edge.first]+=edge.second,-edge.first);
        }
        if(cut<best){best=cut;product=1LL*group[chosen]*(n-group[chosen]);}
        for(const auto& edge:adj[chosen]){
            int next=edge.first;
            if(next!=prev){const int sum=(adj[prev][next]+=edge.second);adj[next][prev]=sum;}
            adj[next].erase(chosen);
        }
        adj[chosen].clear();alive.erase(chosen);group[prev]+=group[chosen];
    }
    if(best!=3)throw std::runtime_error("expected a global cut of exactly three wires");
    std::cout<<product<<'\n';
}
