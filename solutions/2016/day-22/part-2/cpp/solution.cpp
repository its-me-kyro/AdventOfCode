// 2016 Day 22 Part 2: Grid Computing
// Original story: https://adventofcode.com/2016/day/22
// Problem: Move goal data to origin.
// Approach: Search empty-node/goal positions when capacity invariants justify reduction; otherwise track full storage states.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <regex>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct Node { int x,y,capacity,used,avail; };

long long viable(const std::vector<Node>& nodes) {
    long long count=0;
    for(std::size_t i=0;i<nodes.size();++i) if(nodes[i].used)
        for(std::size_t j=0;j<nodes.size();++j)
            if(i!=j && nodes[i].used<=nodes[j].avail) ++count;
    return count;
}

int minimum_moves(const std::vector<Node>& nodes) {
    const int n=static_cast<int>(nodes.size());
    std::map<std::pair<int,int>,int> pos;
    std::vector<int> used,holes;
    for(int i=0;i<n;++i) {
        pos[{nodes[i].x,nodes[i].y}]=i;
        used.push_back(nodes[i].used);
        if(nodes[i].used==0) holes.push_back(i);
    }
    const int origin=pos.at({0,0});
    int goal=origin;
    std::vector<std::vector<int>> adj(n);
    for(int i=0;i<n;++i) {
        auto [x,y,c,u,a]=nodes[i];
        if(y==0 && x>nodes[goal].x) goal=i;
        for(auto p: {std::make_pair(x-1,y),{x+1,y},{x,y-1},{x,y+1}})
            if(auto j=pos.find(p);j!=pos.end()) adj[i].push_back(j->second);
    }
    if(goal==origin) return 0;
    if(holes.size()==1) {
        const int hole=holes.front();
        std::vector<bool> mobile(n);
        std::vector<int> loads;
        int min_cap=std::numeric_limits<int>::max(),max_cap=0;
        for(int i=0;i<n;++i) if((mobile[i]=used[i]<=nodes[hole].capacity)) {
            if(used[i]) loads.push_back(used[i]);
            min_cap=std::min(min_cap,nodes[i].capacity);
            max_cap=std::max(max_cap,nodes[i].capacity);
        }
        std::sort(loads.begin(),loads.end());
        bool safe=mobile[origin] && mobile[goal] && !loads.empty() && loads.back()<=min_cap
          && (loads.size()<2 || 0LL+loads[0]+loads[1]>max_cap);
        // The checks prove that the only possible moves swap a mobile load with the hole.
        if(safe) for(int i=0;i<n;++i) if(!mobile[i]) for(int j:adj[i])
            if(mobile[j] ? used[i]<=nodes[j].capacity || loads[0]<=nodes[i].avail
                         : used[i]<=nodes[j].avail) safe=false;
        if(safe) {
            std::size_t start=static_cast<std::size_t>(hole)*n+goal;
            std::vector<bool> seen(static_cast<std::size_t>(n)*n);
            seen[start]=true;
            std::queue<std::pair<std::size_t,int>> q;
            q.emplace(start,0);
            while(!q.empty()) {
                const auto [s,d]=q.front(); q.pop();
                int h=s/n,g=s%n;
                if(g==origin) return d;
                for(int j:adj[h]) if(mobile[j]) {
                    std::size_t step=static_cast<std::size_t>(j)*n+(j==g?h:g);
                    if(!seen[step]) { seen[step]=true; q.emplace(step,d+1); }
                }
            }
            return -1;
        }
    }
    using State=std::pair<std::vector<int>,int>;
    std::set<State> seen;
    std::queue<std::pair<State,int>> q;
    seen.emplace(used,goal); q.emplace(State{used,goal},0);
    while(!q.empty()) {
        auto [s,d]=std::move(q.front());q.pop();
        const auto& [amounts,g]=s;
        if(g==origin) return d;
        for(int i=0;i<n;++i) if(amounts[i]) for(int j:adj[i]) {
            if(amounts[i]>nodes[j].capacity-amounts[j]) continue;
            State next{amounts,g==i?j:g};
            next.first[j]+=next.first[i]; next.first[i]=0;
            if(seen.insert(next).second) q.emplace(std::move(next),d+1);
        }
    }
    return -1;
}

int main() {
    std::ifstream f("input.txt");
    const std::regex line(R"(node-x(\d+)-y(\d+)\s+(\d+)T\s+(\d+)T\s+(\d+)T)");
    std::vector<Node> nodes;
    std::string s; std::smatch m;
    while(std::getline(f,s)) if(std::regex_search(s,m,line))
        nodes.push_back({std::stoi(m[1]),std::stoi(m[2]),std::stoi(m[3]),std::stoi(m[4]),std::stoi(m[5])});
    std::cout << minimum_moves(nodes) << '\n';
}
