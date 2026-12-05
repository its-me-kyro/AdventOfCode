// 2023 Day 23 Part 1: A Long Walk
// Original story: https://adventofcode.com/2023/day/23
// Problem: Find longest simple hike with slopes.
// Approach: Compress degree-two corridors into weighted graph respecting slope directions; DFS simple paths.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

int main() {
    constexpr int part=1;
    std::ifstream input("input.txt");
    if(!input) throw std::runtime_error("cannot read input.txt");
    std::vector<std::string> rows; std::string line;
    while(std::getline(input,line)){if(!line.empty() && line.back()=='\r')line.pop_back();rows.push_back(line);}
    while(!rows.empty() && rows.back().empty()) rows.pop_back();
    if(rows.empty() || rows[0].empty())throw std::runtime_error("expected a rectangular trail map");
    const int h=static_cast<int>(rows.size()), w=static_cast<int>(rows[0].size());
    for(const auto& row:rows)if(static_cast<int>(row.size())!=w)throw std::runtime_error("expected a rectangular trail map");
    const std::array<int,4> dy{-1,0,1,0}, dx{0,1,0,-1}; const int n=h*w;
    auto inside=[=](int y,int x){return 0<=y&&y<h&&0<=x&&x<w;};
    std::vector<std::vector<int>> adj(n); std::vector<int> force(n,-2), top,bottom,id(n,-1),vertices;
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        char tile=rows[y][x];if(tile=='#')continue;
        const int i=y*w+x;
        if(y==0)top.push_back(i);
        if(y==h-1)bottom.push_back(i);
        for(int dir=0;dir<4;++dir){
            int yy=y+dy[dir],xx=x+dx[dir];
            if(inside(yy,xx)&&rows[yy][xx]!='#')adj[i].push_back(yy*w+xx);
        }
        auto slope=std::string("^>v<").find(tile);
        if(part==1 && slope!=std::string::npos){int yy=y+dy[slope],xx=x+dx[slope];force[i]=inside(yy,xx)?yy*w+xx:-1;}
    }
    if(top.size()!=1 || bottom.size()!=1)throw std::runtime_error("expected a single entrance and exit");
    const int start=top.front(), end=bottom.front();
    for(int i=0;i<n;++i)if(rows[i/w][i%w]!='#' && (i==start||i==end||adj[i].size()!=2)){
        id[i]=static_cast<int>(vertices.size());vertices.push_back(i);
    }
    std::vector<std::vector<std::pair<int,int>>> graph(vertices.size());
    for(int origin:vertices){
        auto& edges=graph[id[origin]];
        for(int next:adj[origin]){
            if(force[origin]!=-2 && force[origin]!=next)continue;
            int prev=origin,cur=next,len=1;bool legal=true;
            while(id[cur]<0){
                int step=adj[cur][0]==prev?adj[cur][1]:adj[cur][0];
                if(force[cur]!=-2 && force[cur]!=step){legal=false;break;}
                prev=cur;cur=step;++len;
            }
            if(legal && cur!=origin)edges.emplace_back(id[cur],len);
        }
        std::sort(edges.begin(),edges.end(),[](const auto& a,const auto& b){return a.second>b.second;});
    }
    int best=-1, goal=id[end];std::vector<bool> used(graph.size());
    std::vector<unsigned long long> stamp(graph.size());unsigned long long generation=0;
    auto can_reach=[&](int node){
        const auto tag=++generation;
        std::vector<int> pending{node};stamp[node]=tag;
        while(!pending.empty()){
            int here=pending.back();pending.pop_back();if(here==goal)return true;
            for(const auto& edge:graph[here])if(!used[edge.first]&&stamp[edge.first]!=tag){stamp[edge.first]=tag;pending.push_back(edge.first);}
        }
        return false;
    };
    std::function<void(int,int)> dfs=[&](int node,int distance){
        if(node==goal){best=std::max(best,distance);return;}
        if(!can_reach(node))return;
        for(const auto& edge:graph[node])if(!used[edge.first]){
            used[edge.first]=true;dfs(edge.first,distance+edge.second);used[edge.first]=false;
        }
    };
    used[id[start]]=true;dfs(id[start],0);
    if(best<0)throw std::runtime_error("there is no legal path");
    std::cout<<best<<'\n';
}
