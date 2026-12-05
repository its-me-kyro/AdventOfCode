// 2024 Day 12 Part 2: Garden Groups
// Original story: https://adventofcode.com/2024/day/12
// Problem: Sum area times number of straight sides.
// Approach: Count convex and concave corners per region cell; total corners equals sides.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
int main(){
    constexpr int part=2;
    ifstream in("input.txt");vector<string> g;string line;
    while(getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();g.push_back(line);}
    if(g.empty()||g[0].empty())throw runtime_error("Missing garden map");
    for(const auto& s:g)if(s.size()!=g[0].size())throw runtime_error("Ragged map");
    const int h=static_cast<int>(g.size()),w=static_cast<int>(g[0].size());
    constexpr array<int,4> dx{1,0,-1,0},dy{0,1,0,-1};
    vector<vector<bool>> seen(h,vector<bool>(w));
    uint64_t total=0;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        if(seen[y][x])continue;
        const auto same=[&](int a,int b){return a>=0&&b>=0&&a<w&&b<h&&g[b][a]==g[y][x];};
        vector<pair<int,int>> q{{x,y}};seen[y][x]=true;
        uint64_t perimeter=0,corners=0;
        for(size_t i=0;i<q.size();i++){
            const auto [a,b]=q[i];
            for(size_t k=0;k<4;k++){
                const auto j=(k+1)%4;
                const int nx=a+dx[k],ny=b+dy[k];
                const bool first=same(nx,ny),second=same(a+dx[j],b+dy[j]);
                if(!first)++perimeter;
                else if(!seen[ny][nx]){seen[ny][nx]=true;q.emplace_back(nx,ny);}
                if((!first&&!second)||(first&&second&&!same(nx+dx[j],ny+dy[j])))++corners;
            }
        }
        total+=q.size()*(part==1?perimeter:corners);
    }
    cout<<total<<'\n';
}
