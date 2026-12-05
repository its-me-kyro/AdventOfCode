// 2022 Day 16 Part 1: Proboscidea Volcanium
// Original story: https://adventofcode.com/2022/day/16
// Problem: Maximize pressure released in 30 minutes.
// Approach: Compute shortest paths between useful valves and use bitmask DP over time/location/opened valves.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
using ll=long long;
int main() {
    std::ifstream in("input.txt");
    std::regex name("[A-Z]{2}"), number("[0-9]+");
    std::map<std::string,std::vector<std::string>> graph;
    std::map<std::string,ll> rates;
    for(std::string line;std::getline(in,line);) {
        if(line.empty()) continue;
        std::vector<std::string> ids;
        for(std::sregex_iterator i(line.begin(),line.end(),name),e;i!=e;++i) ids.push_back(i->str());
        std::smatch match;
        std::regex_search(line,match,number);
        graph[ids.front()]={ids.begin()+1,ids.end()};
        rates[ids.front()]=std::stoll(match.str());
    }
    std::vector<std::string> active;
    for(const auto& [id,rate]:rates) if(rate>0) active.push_back(id);
    const int n=static_cast<int>(active.size());
    if(n>22) throw std::runtime_error("too many openable valves for the puzzle-sized subset table");
    std::vector<std::vector<int>> dist(n+1,std::vector<int>(n,1000000));
    for(int i=0;i<=n;i++) {
        auto src=i==n?"AA":active[i];
        std::queue<std::string> q;
        std::map<std::string,int> d{{src,0}};
        q.push(src);
        while(!q.empty()) {
            auto x=q.front(); q.pop();
            for(const auto& next:graph.at(x)) if(!d.count(next)) {
                d[next]=d[x]+1;
                q.push(next);
            }
        }
        for(int j=0;j<n;j++) if(d.count(active[j])) dist[i][j]=d[active[j]];
    }
    std::vector<ll> best(1<<n);
    std::unordered_map<ll,ll> seen;
    std::function<void(int,int,int,ll)> visit=[&](int v,int t,int mask,ll score) {
        ll key=(static_cast<ll>(mask)*(n+1)+v)*31+t;
        auto pos=seen.find(key);
        if(pos!=seen.end() && pos->second>=score) return;
        seen[key]=score;
        best[mask]=std::max(best[mask],score);
        for(int i=0;i<n;i++) {
            int time=t-dist[v][i]-1;
            if(time>0 && !(mask&(1<<i))) visit(i,time,mask|(1<<i),score+time*rates.at(active[i]));
        }
    };
    visit(n,1==1?30:26,0,0);
    ll answer=0;
    if(1==1) answer=*std::max_element(best.begin(),best.end());
    else {
        auto subset=best;
        int full=(1<<n)-1;
        for(int i=0;i<n;i++)
            for(int mask=0;mask<=full;mask++) if(mask&(1<<i))
                subset[mask]=std::max(subset[mask],subset[mask^(1<<i)]);
        for(int mask=0;mask<=full;mask++) answer=std::max(answer,best[mask]+subset[full^mask]);
    }
    std::cout<<answer<<'\n';
}
