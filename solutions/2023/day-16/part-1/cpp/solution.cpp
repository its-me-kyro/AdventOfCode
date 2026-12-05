// 2023 Day 16 Part 1: The Floor Will Be Lava
// Original story: https://adventofcode.com/2023/day/16
// Problem: Count energized cells from starting beam.
// Approach: Traverse states (cell,direction), split/reflect per tile, stop repeats.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using State=std::array<int,3>;
int main(){
    std::ifstream in("input.txt");
    std::vector<std::string> g;
    for(std::string row;std::getline(in,row);){
        if(!row.empty()&&row.back()=='\r')row.pop_back();
        g.push_back(row);
    }
    const int H=g.size(),W=g.at(0).size(),dy[]={0,1,0,-1},dx[]={1,0,-1,0};
    if(!W||!std::all_of(g.begin(),g.end(),[&](const auto& row){return int(row.size())==W;}))
        throw std::runtime_error("nonrectangular grid");
    auto energize=[&](State start){
        std::vector<State> stack{start};
        std::vector<unsigned char> seen(static_cast<std::size_t>(H)*W);
        int count=0;
        while(!stack.empty()){
            const auto [y,x,d]=stack.back();stack.pop_back();
            if(y<0||y>=H||x<0||x>=W)continue;
            auto& mask=seen[static_cast<std::size_t>(y)*W+x];
            if(mask&(1<<d))continue;
            if(!mask)++count;
            mask|=1<<d;
            auto move=[&](int n){stack.push_back({y+dy[n],x+dx[n],n});};
            const char t=g[y][x];
            if(t=='/')move(3-d);
            else if(t=='\\')move(d^1);
            else if(t=='|'&&d%2==0){move(1);move(3);}
            else if(t=='-'&&d%2==1){move(0);move(2);}
            else if(t=='.'||t=='|'||t=='-')move(d);
            else throw std::runtime_error("unknown tile");
        }
        return count;
    };
    int best=energize({0,0,0});
    if(PART==2){
        for(int y=0;y<H;++y)best=std::max({best,energize({y,0,0}),energize({y,W-1,2})});
        for(int x=0;x<W;++x)best=std::max({best,energize({0,x,1}),energize({H-1,x,3})});
    }
    std::cout<<best<<'\n';
}
