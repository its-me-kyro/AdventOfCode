// 2019 Day 10 Part 2: Monitoring Station
// Original story: https://adventofcode.com/2019/day/10
// Problem: Find 200th vaporized asteroid.
// Approach: Group by angle clockwise from up, sort by distance and remove nearest in rotations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr bool laser=true;

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using I=std::int64_t;
using Pair=std::pair<I,I>;
using Hit=std::tuple<I,I,I>;
using Rays=std::map<Pair,std::vector<Hit>>;

int main(int argc,char** argv) {
    I remaining=200;
    if(argc!=1){
        if(argc!=3||std::string(argv[1])!="--nth") throw std::runtime_error("expected --nth N");
        remaining=std::stoll(argv[2]);
    }
    if(remaining<1) throw std::runtime_error("--nth must be positive");
    std::ifstream in("input.txt");
    if(!in) throw std::runtime_error("cannot read input.txt");
    std::vector<Pair> points;
    I row=0;
    for(std::string s;std::getline(in,s);++row){
        if(s.size()>1000000000u||row>=1000000000) throw std::runtime_error("map exceeds exact 64-bit geometry limits");
        for(std::size_t x=0;x<s.size();++x) if(s[x]=='#') points.emplace_back(x,row);
    }
    if(points.empty()) throw std::runtime_error("no asteroids");
    Rays best;
    for(auto [x,y]:points){
        Rays next;
        for(auto [a,b]:points){
            const I dx=a-x,dy=b-y;
            if(!dx&&!dy) continue;
            const I g=std::gcd(dx,dy);
            next[{dx/g,dy/g}].emplace_back(g,a,b);
        }
        if(next.size()>best.size()) best=std::move(next);
    }
    if(!laser){std::cout<<best.size()<<'\n';return 0;}
    if(static_cast<std::size_t>(remaining)>=points.size()) throw std::runtime_error("fewer asteroids than requested");
    std::vector<Pair> order;
    for(auto& [key,items]:best){
        order.push_back(key);
        std::sort(items.rbegin(),items.rend());
    }
    const auto half=[](I x,I y){return y>0||(y==0&&x>=0)?0:1;};
    std::sort(order.begin(),order.end(),[&](Pair a,Pair b){
        const I x=-a.second,y=a.first,u=-b.second,v=b.first;
        const auto h=half(x,y)-half(u,v);
        return h?h<0:x*v-y*u>0;
    });
    for(;;) for(auto key:order){
        auto& line=best.at(key);
        if(line.empty())continue;
        const auto [g,x,y]=line.back();line.pop_back();
        if(--remaining==0){std::cout<<100*x+y<<'\n';return 0;}
    }
}
