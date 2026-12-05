// 2016 Day 24 Part 1: Air Duct Spelunking
// Original story: https://adventofcode.com/2016/day/24
// Problem: Find shortest tour visiting all numbered points from zero.
// Approach: BFS pairwise grid distances then subset DP or permutations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ifstream input("input.txt");
    std::vector<std::string> grid;
    std::map<char,std::pair<int,int>> markers;
    std::string row;
    while(std::getline(input,row)) {
        if(!row.empty() && row.back()=='\r') row.pop_back();
        for(int x=0;x<static_cast<int>(row.size());++x)
            if(row[x]>='0'&&row[x]<='9') markers[row[x]]={x,static_cast<int>(grid.size())};
        grid.push_back(row);
    }
    std::vector<std::pair<int,int>> places;
    for(const auto& item:markers) places.push_back(item.second);
    const int n=static_cast<int>(places.size()), inf=1000000000, full=(1<<n)-1;
    std::vector<std::vector<int>> dist(n,std::vector<int>(n,inf));
    for(int i=0;i<n;++i) {
        std::vector<std::vector<int>> seen;
        for(const auto& s:grid) seen.emplace_back(s.size(),inf);
        auto [sx,sy]=places[i]; seen[sy][sx]=0;
        std::queue<std::pair<int,int>> q; q.push(places[i]);
        while(!q.empty()) {
            auto [x,y]=q.front(); q.pop();
            for(auto [a,b]: {std::make_pair(x-1,y),{x+1,y},{x,y-1},{x,y+1}}) {
                if(b<0||b>=static_cast<int>(grid.size())||a<0||a>=static_cast<int>(grid[b].size())
                   ||grid[b][a]=='#'||seen[b][a]!=inf) continue;
                seen[b][a]=seen[y][x]+1;q.emplace(a,b);
            }
        }
        for(int j=0;j<n;++j) {
            auto [x,y]=places[j];dist[i][j]=seen[y][x];
        }
    }
    std::vector<std::vector<int>> dp(full+1,std::vector<int>(n,inf));
    dp[1][0]=0;
    for(int mask=1;mask<=full;++mask) for(int i=0;i<n;++i) {
        if(dp[mask][i]==inf) continue;
        for(int j=0;j<n;++j) if(!(mask&(1<<j))) {
            const int updated=mask|(1<<j);
            dp[updated][j]=std::min(dp[updated][j],dp[mask][i]+dist[i][j]);
        }
    }
    int ans=inf;
    for(int i=0;i<n;++i) ans=std::min(ans,dp[full][i]+(false?dist[i][0]:0));
    std::cout<<(ans==inf?-1:ans)<<'\n';
}
