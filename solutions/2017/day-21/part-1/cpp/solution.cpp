// 2017 Day 21 Part 1: Fractal Art
// Original story: https://adventofcode.com/2017/day/21
// Problem: Count lit pixels after five enhancement rounds.
// Approach: Index rules by rotations/reflections, split grid into 2 or 3 blocks and stitch outputs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr int PART = 1;
using Grid=std::vector<std::string>;
Grid parse(const std::string& s){
    std::stringstream in(s);Grid g;std::string row;
    while(std::getline(in,row,'/'))g.push_back(row);
    return g;
}
Grid rotate(const Grid& g){
    auto r=g;size_t n=g.size();
    for(size_t y=0;y<n;++y)for(size_t x=0;x<n;++x)r[y][x]=g[n-1-x][y];
    return r;
}
int main(int argc,char** argv){
    int steps=PART==1?5:18;
    if(argc==3 && std::string(argv[1])=="--steps")steps=std::stoi(argv[2]);
    else if(argc!=1)throw std::invalid_argument("invalid steps option");
    if(steps<0)throw std::invalid_argument("negative steps");
    std::ifstream in("input.txt");std::map<Grid,Grid> rules;std::string a,arrow,b;
    while(in>>a>>arrow>>b){
        Grid g=parse(a),dst=parse(b);
        auto remember=[&](const Grid& key){
            auto result=rules.emplace(key,dst);
            if(result.first->second!=dst)throw std::invalid_argument("inconsistent rules");
        };
        for(int i=0;i<4;++i){
            remember(g);
            Grid flip=g;for(auto& row:flip)std::reverse(row.begin(),row.end());
            remember(flip);g=rotate(g);
        }
    }
    Grid g={".#.","..#","###"};
    for(int step=0;step<steps;++step){
        size_t d=g.size()%2==0?2:3;Grid next;
        for(size_t y=0;y<g.size();y+=d){
            Grid rows(d+1);
            for(size_t x=0;x<g.size();x+=d){
                Grid block;for(size_t r=0;r<d;++r)block.push_back(g[y+r].substr(x,d));
                auto const& tile=rules.at(block);
                for(size_t r=0;r<=d;++r)rows[r]+=tile[r];
            }
            next.insert(next.end(),rows.begin(),rows.end());
        }
        g=std::move(next);
    }
    size_t total=0; for(auto const& row:g)total+=std::count(row.begin(),row.end(),'#');
    std::cout<<total<<'\n';
}
