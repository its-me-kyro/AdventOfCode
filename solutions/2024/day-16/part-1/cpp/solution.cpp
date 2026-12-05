// 2024 Day 16 Part 1: Reindeer Maze
// Original story: https://adventofcode.com/2024/day/16
// Problem: Find minimum score with turn cost 1000 and move cost one.
// Approach: Dijkstra over position and heading starting east, separate rotation and forward edges.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <utility>
#include <vector>
int main() {
    std::ifstream input("input.txt");
    std::string line,data;
    int width=0;
    while(std::getline(input,line)) {
        if(!line.empty() && line.back()=='\r') line.pop_back();
        if(!width) width=static_cast<int>(line.size());
        data+=line;
    }
    const int n=static_cast<int>(data.size()), s=static_cast<int>(data.find('S')), e=static_cast<int>(data.find('E'));
    constexpr long long inf=std::numeric_limits<long long>::max()/4;
    const std::array<int,4> shifts{1,width,-1,-width};
    const std::vector<int> ends{4*e,4*e+1,4*e+2,4*e+3};
    const auto dist=[&](const std::vector<int>& sources,bool reverse) {
        using Entry=std::pair<long long,int>;
        std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> q;
        std::vector<long long> d(n*4,inf);
        for(int a:sources){d[a]=0;q.emplace(0,a);}
        const auto add=[&](int x,long long c){if(c<d[x]){d[x]=c;q.emplace(c,x);}};
        while(!q.empty()){
            const auto [c,x]=q.top();q.pop();if(c!=d[x])continue;
            const int f=x%4,p=x/4,delta=shifts[f]*(reverse?-1:1),v=p+delta;
            add(p*4+(f+1)%4,c+1000);add(p*4+(f+3)%4,c+1000);
            if(v>=0 && v<n && data[v]!='#' && ((f%2!=0)||v/width==p/width)) add(v*4+f,c+1);
        }
        return d;
    };
    const auto ahead=dist({4*s},false);
    long long best=inf;
    for(int t:ends)best=std::min(best,ahead[t]);
    if(best==inf){std::cout<<(PART==1?-1:0)<<'\n';return 0;}
    if(PART==1){std::cout<<best<<'\n';return 0;}
    const auto back=dist(ends,true);
    int tiles=0;
    for(int p=0;p<n;++p) for(int f=0;f<4;++f) {
        if(ahead[4*p+f]+back[4*p+f]==best){++tiles;break;}
    }
    std::cout<<tiles<<'\n';
}
