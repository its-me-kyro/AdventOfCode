// 2022 Day 12 Part 2: Hill Climbing Algorithm
// Original story: https://adventofcode.com/2022/day/12
// Problem: Find shortest from any lowest-height cell.
// Approach: Reverse BFS from E with reversed elevation constraint and minimize distance over height a.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
constexpr int part=2;
int main(){
    std::ifstream in("input.txt");std::vector<std::string> rows;std::string line;
    while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();rows.push_back(line);}
    if(rows.empty() || rows[0].empty())throw std::runtime_error("empty map");
    int h=static_cast<int>(rows.size()),w=static_cast<int>(rows[0].size()),s=-1,e=-1;
    std::vector<int> height(w*h),dist(w*h,-1);
    for(int y=0;y<h;++y){
        if(static_cast<int>(rows[y].size())!=w)throw std::runtime_error("nonrectangular map");
        for(int x=0;x<w;++x){char c=rows[y][x];int n=y*w+x;if(c=='S'){s=n;c='a';}if(c=='E'){e=n;c='z';}height[n]=c-'a';}
    }
    if(s<0 || e<0)throw std::runtime_error("missing endpoint");
    std::queue<int> q;q.push(e);dist[e]=0;
    const std::vector<std::pair<int,int>> moves={{1,0},{-1,0},{0,1},{0,-1}};
    while(!q.empty()){
        int n=q.front();q.pop();
        for(auto [dx,dy]:moves){
            int x=n%w+dx,y=n/w+dy;if(x<0||y<0||x>=w||y>=h)continue;
            int m=y*w+x;if(dist[m]<0&&height[m]+1>=height[n]){dist[m]=dist[n]+1;q.push(m);}
        }
    }
    int best=std::numeric_limits<int>::max();
    for(int i=0;i<w*h;++i)if(height[i]==0&&dist[i]>=0)best=std::min(best,dist[i]);
    std::cout<<(part==1?dist[s]:best==std::numeric_limits<int>::max()?-1:best)<<'\n';
}
