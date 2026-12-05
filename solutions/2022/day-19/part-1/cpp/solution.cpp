// 2022 Day 19 Part 1: Not Enough Minerals
// Original story: https://adventofcode.com/2022/day/19
// Problem: Sum blueprint quality at 24 minutes.
// Approach: DFS resource/robot states with capped resources, optimistic geode bounds and memoization.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>
using A=std::array<int,3>;
using B=std::array<int,4>;
int solve(const std::array<A,4>& cost,int minutes) {
    A cap{};
    for(auto c:cost)for(int j=0;j<3;j++)cap[j]=std::max(cap[j],c[j]);
    std::unordered_map<std::string,int> memo;
    std::function<int(int,A,B)> search=[&](int t,A stock,B robots){
        if(t<=1) return t*robots[3];
        for(int j=0;j<3;j++)stock[j]=std::min(stock[j],cap[j]*t-robots[j]*(t-1));
        std::string key=std::to_string(t)+":";
        for(int i:stock)key+=std::to_string(i)+",";
        for(int i:robots)key+=std::to_string(i)+",";
        if(auto it=memo.find(key);it!=memo.end())return it->second;
        int best=t*robots[3];
        for(int i=3;i>=0;i--) {
            if(i<3&&robots[i]>=cap[i])continue;
            int wait=0;
            for(int j=0;j<3;j++)if(cost[i][j]>stock[j]){
                if(!robots[j]){wait=t;break;}
                wait=std::max(wait,(cost[i][j]-stock[j]+robots[j]-1)/robots[j]);
            }
            int d=wait+1,n=t-d;
            if(d>=t)continue;
            B rates=robots; ++rates[i];
            const int base=robots[3]*d;
            if(base+rates[3]*n+n*(n-1)/2<=best)continue;
            A next=stock;
            for(int j=0;j<3;j++)next[j]+=d*robots[j]-cost[i][j];
            best=std::max(best,base+search(n,next,rates));
        }
        return memo[key]=best;
    };
    return search(minutes,{0,0,0},{1,0,0,0});
}
int main(int argc,char** argv) {
    int minutes=1==1?24:32;
    if(argc==3&&std::string(argv[1])=="--minutes")minutes=std::stoi(argv[2]);
    std::ifstream in("input.txt"); const std::regex digits("[0-9]+");
    long long ans=1==1?0:1;int count=0;
    for(std::string line;std::getline(in,line);){
        std::vector<int> n;
        for(std::sregex_iterator i(line.begin(),line.end(),digits),end;i!=end;++i)n.push_back(std::stoi(i->str()));
        if(n.empty())continue;
        if(1==2&&count==3)break;
        int value=solve({A{n[1],0,0},A{n[2],0,0},A{n[3],n[4],0},A{n[5],0,n[6]}},minutes);
        if(1==1)ans+=static_cast<long long>(n[0])*value;else ans*=value;
        ++count;
    }
    std::cout<<ans<<'\n';
}
