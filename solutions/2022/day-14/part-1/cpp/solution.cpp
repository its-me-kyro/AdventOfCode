// 2022 Day 14 Part 1: Regolith Reservoir
// Original story: https://adventofcode.com/2022/day/14
// Problem: Count sand resting before falling into abyss.
// Approach: Parse rock segments; simulate down/down-left/down-right priority until abyss.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
constexpr int part=1;
int main(){
    using Point=std::pair<long long,long long>;
    std::ifstream in("input.txt");if(!in)throw std::runtime_error("missing input");
    std::set<Point> occupied;long long deep=0;
    auto add=[&](Point p){occupied.insert(p);deep=std::max(deep,p.second);};
    std::regex coord("(-?[0-9]+),(-?[0-9]+)");std::string line;
    while(std::getline(in,line)){
        std::vector<Point> path;
        for(std::sregex_iterator i(line.begin(),line.end(),coord),end;i!=end;++i)
            path.emplace_back(std::stoll((*i)[1]),std::stoll((*i)[2]));
        if(path.empty())continue;
        add(path[0]);
        for(std::size_t i=1;i<path.size();++i){
            auto [x,y]=path[i-1];auto [u,v]=path[i];
            int dx=(u>x)-(u<x),dy=(v>y)-(v<y);
            if(dx&&dy)throw std::runtime_error("diagonal rock");
            while(x!=u||y!=v){x+=dx;y+=dy;add({x,y});}
        }
    }
    std::vector<Point> stack;Point source{500,0};
    if(!occupied.count(source))stack.push_back(source);
    long long count=0,floor=deep+2;
    while(!stack.empty()){
        auto [x,y]=stack.back();if(part==1&&y>deep)break;
        bool down=false;
        if(part==1||y+1<floor)for(long long u:{x,x-1,x+1})if(!occupied.count({u,y+1})){
            stack.emplace_back(u,y+1);down=true;break;
        }
        if(!down){occupied.emplace(x,y);stack.pop_back();++count;}
    }
    std::cout<<count<<'\n';
}
