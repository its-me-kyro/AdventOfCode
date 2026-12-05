// 2021 Day 15 Part 2: Chiton
// Original story: https://adventofcode.com/2021/day/15
// Problem: Find risk in 5x tiled grid.
// Approach: Compute wrapped risk from base cell and tile offsets, reuse Dijkstra.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <functional>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

constexpr int PART = 2;
int main() {
    std::ifstream in("input.txt");
    std::vector<std::string> grid;
    for(std::string s; std::getline(in,s);) {
        if(!s.empty() && s.back()=='\r') s.pop_back();
        grid.push_back(s);
    }
    if(grid.empty() || grid[0].empty()) throw std::runtime_error("Empty grid");
    const auto h=grid.size(),w=grid[0].size();
    for(const auto& s:grid)
        if(s.size()!=w || s.find_first_not_of("123456789")!=std::string::npos)
            throw std::runtime_error("Invalid grid");
    const auto H=h*(PART==1?1:5),W=w*(PART==1?1:5),N=H*W;
    using Entry=std::pair<long long,std::size_t>;
    std::vector<long long> d(N,std::numeric_limits<long long>::max());
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> q;
    d[0]=0;q.emplace(0,0);
    while(!q.empty()){
        const auto [cost,i]=q.top();q.pop();
        if(cost!=d[i])continue;
        if(i==N-1){std::cout<<cost<<'\n';return 0;}
        const auto y=i/W,x=i%W;
        auto visit=[&](std::size_t a,std::size_t b){
            const auto j=b*W+a;
            const long long next=cost+static_cast<long long>((grid[b%h][a%w]-'1'+b/h+a/w)%9)+1;
            if(next<d[j]){d[j]=next;q.emplace(next,j);}
        };
        if(x)visit(x-1,y);
        if(x+1<W)visit(x+1,y);
        if(y)visit(x,y-1);
        if(y+1<H)visit(x,y+1);
    }
}
