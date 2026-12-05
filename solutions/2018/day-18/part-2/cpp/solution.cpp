// 2018 Day 18 Part 2: Settlers of The North Pole
// Original story: https://adventofcode.com/2018/day/18
// Problem: Find value after one billion minutes.
// Approach: Detect repeated entire grid, jump by cycle length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
int main(){
    std::ifstream in("input.txt");
    std::vector<std::string> state;std::string row;
    while(std::getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();state.push_back(row);}
    if(state.empty()||state[0].empty())throw std::runtime_error("Empty acre grid");
    const int h=state.size(),w=state[0].size();
    for(const auto&r:state)if(static_cast<int>(r.size())!=w)throw std::runtime_error("Nonrectangular acre grid");
    long long t=0,limit=PART==1?10:1000000000;
    std::map<std::vector<std::string>,long long> seen;
    while(t<limit){
        auto old=seen.find(state);
        if(old!=seen.end()){
            const auto period=t-old->second,skip=(limit-t)/period;
            if(skip){t+=skip*period;continue;}
        }
        seen[state]=t;
        auto next=state;
        for(int y=0;y<h;++y)for(int x=0;x<w;++x){
            int trees=0,yards=0;
            for(int b=std::max(0,y-1);b<std::min(h,y+2);++b)
                for(int a=std::max(0,x-1);a<std::min(w,x+2);++a)if(a!=x||b!=y){trees+=state[b][a]=='|';yards+=state[b][a]=='#';}
            char c=state[y][x];
            next[y][x]=c=='.'?(trees>=3?'|':'.'):c=='|'?(yards>=3?'#':'|'):(trees&&yards?'#':'.');
        }
        state.swap(next);++t;
    }
    long long trees=0,yards=0;
    for(const auto&r:state){trees+=std::count(r.begin(),r.end(),'|');yards+=std::count(r.begin(),r.end(),'#');}
    std::cout<<trees*yards<<'\n';
}
