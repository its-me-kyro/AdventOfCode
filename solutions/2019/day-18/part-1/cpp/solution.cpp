// 2019 Day 18 Part 1: Many-Worlds Interpretation
// Original story: https://adventofcode.com/2019/day/18
// Problem: Find shortest route collecting all keys.
// Approach: Precompute reachable key paths with door requirements, Dijkstra on positions and key bitmask.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using State=std::pair<std::array<int,4>,int>;
int main(){
    std::ifstream in("input.txt");
    std::vector<std::string> rows;
    std::string line;
    int w=0;
    while(std::getline(in,line)){
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        w=std::max(w,static_cast<int>(line.size()));rows.push_back(line);
    }
    w+=2;
    std::vector<char> g(w*(rows.size()+2),'#');
    std::vector<int> starts;
    for(int y=0;y<static_cast<int>(rows.size());++y)
        for(int x=0;x<static_cast<int>(rows[y].size());++x){
            int p=(y+1)*w+x+1;g[p]=rows[y][x];if(g[p]=='@') starts.push_back(p);
        }
    if(PART==2 && starts.size()==1){
        const int p=starts[0];
        for(int d:{0,1,-1,w,-w}) g.at(p+d)='#';
        starts={p-w-1,p-w+1,p+w-1,p+w+1};
        for(int q:starts)g.at(q)='@';
    }
    const int n=PART==1?1:4;
    if(static_cast<int>(starts.size())!=n) throw std::runtime_error("Unexpected entrance count");
    int target=0;
    for(char c:g)if(c>='a'&&c<='z')target|=1<<(c-'a');
    using Move=std::tuple<int,int,int>;
    std::map<std::pair<int,int>,std::vector<Move>> cache;
    auto reach=[&](int p,int keys)->const std::vector<Move>&{
        auto [it,fresh]=cache.try_emplace({p,keys});
        if(!fresh)return it->second;
        auto& out=it->second;
        std::vector<bool> seen(g.size());
        std::queue<std::pair<int,int>> q;
        q.emplace(p,0);seen[p]=true;
        while(!q.empty()){
            auto [at,d]=q.front();q.pop();
            for(int k:{1,-1,w,-w}){
                int x=at+k;char c=g[x];
                if(seen[x]||c=='#'||c==' '||(c>='A'&&c<='Z'&&!(keys&(1<<(c-'A')))))continue;
                seen[x]=true;
                if(c>='a'&&c<='z'&&!(keys&(1<<(c-'a'))))out.emplace_back(x,1<<(c-'a'),d+1);
                else q.emplace(x,d+1);
            }
        }
        return out;
    };
    State s{};for(int i=0;i<n;++i)s.first.at(i)=starts.at(i);
    using Item=std::pair<int,State>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    std::map<State,int> best{{s,0}};q.emplace(0,s);
    while(!q.empty()){
        auto [dist,st]=q.top();q.pop();
        if(best.at(st)!=dist)continue;
        if(st.second==target){std::cout<<dist<<'\n';return 0;}
        for(int i=0;i<n;++i)for(auto [p,b,c]:reach(st.first[i],st.second)){
            auto ns=st;ns.first[i]=p;ns.second|=b;
            std::sort(ns.first.begin(),ns.first.begin()+n);
            auto it=best.find(ns);
            if(it==best.end()||dist+c<it->second){best[ns]=dist+c;q.emplace(dist+c,ns);}
        }
    }
    std::cout<<-1<<'\n';
}
