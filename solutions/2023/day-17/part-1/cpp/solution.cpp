// 2023 Day 17 Part 1: Clumsy Crucible
// Original story: https://adventofcode.com/2023/day/17
// Problem: Find minimum heat loss under straight-run limit three.
// Approach: Dijkstra with position, direction, run length; disallow reverse and fourth straight step.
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
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

int main(){
    std::ifstream in("input.txt");
    std::vector<std::string> g;
    for(std::string row;std::getline(in,row);){
        if(!row.empty()&&row.back()=='\r')row.pop_back();
        g.push_back(row);
    }
    const int H=g.size(),W=g.at(0).size(),dy[]={0,1,0,-1},dx[]={1,0,-1,0};
    if(!W||!std::all_of(g.begin(),g.end(),[&](const auto& row){
        return int(row.size())==W&&row.find_first_not_of("0123456789")==std::string::npos;
    }))throw std::runtime_error("invalid grid");
    const int low=PART==1?1:4,high=PART==1?3:10;
    using State=std::tuple<long long,int,int,int,int>;
    std::priority_queue<State,std::vector<State>,std::greater<State>> queue;
    std::vector<long long> dist(static_cast<std::size_t>(H)*W*4*(high+1),std::numeric_limits<long long>::max());
    auto id=[&](int y,int x,int d,int n){return ((static_cast<std::size_t>(y)*W+x)*4+d)*(high+1)+n;};
    queue.emplace(0,0,0,-1,0);
    while(!queue.empty()){
        const auto[cost,y,x,d,n]=queue.top();queue.pop();
        if(d>=0&&dist[id(y,x,d,n)]!=cost)continue;
        if(y==H-1&&x==W-1&&(d<0||n>=low)){std::cout<<cost<<'\n';return 0;}
        for(int k=0;k<4;++k){
            const int a=y+dy[k],b=x+dx[k];
            if(a<0||a>=H||b<0||b>=W)continue;
            if(d>=0&&(k==(d+2)%4||(k!=d&&n<low)))continue;
            const int nn=k==d?n+1:1;
            if(nn>high)continue;
            const auto next=cost+(g[a][b]-'0');
            auto& prev=dist[id(a,b,k,nn)];
            if(next<prev){prev=next;queue.emplace(next,a,b,k,nn);}
        }
    }
    std::cout<<-1<<'\n';
}
