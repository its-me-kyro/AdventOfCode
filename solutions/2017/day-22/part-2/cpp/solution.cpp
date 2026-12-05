// 2017 Day 22 Part 2: Sporifica Virus
// Original story: https://adventofcode.com/2017/day/22
// Problem: Use four node states for 10 million bursts.
// Approach: Cycle clean/weakened/infected/flagged with state-specific turn and count transitions to infected.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

constexpr int PART = 2;
int main(int argc,char** argv){
    long long bursts=PART==1?10000:10000000;
    if(argc==3 && std::string(argv[1])=="--bursts")bursts=std::stoll(argv[2]);
    else if(argc!=1)throw std::invalid_argument("invalid bursts option");
    if(bursts<0 || bursts>1000000000LL)throw std::invalid_argument("invalid bursts");
    std::ifstream f("input.txt");std::vector<std::string> g;std::string line;
    while(f>>line)g.push_back(line);
    if(g.empty())throw std::invalid_argument("empty grid");
    long long stride=2*(bursts+static_cast<long long>(g.front().size()))+1;
    std::unordered_map<long long,int> cells;
    for(size_t y=0;y<g.size();++y)for(size_t x=0;x<g[y].size();++x)if(g[y][x]=='#'){
        auto ky=static_cast<long long>(y)-static_cast<long long>(g.size()/2);
        auto kx=static_cast<long long>(x)-static_cast<long long>(g[y].size()/2);
        cells[ky*stride+kx]=2;
    }
    std::array<int,4> turn={3,0,1,2},next=PART==1?std::array<int,4>{2,0,0,0}:std::array<int,4>{1,2,3,0};
    std::array<long long,4> velocity={-stride,1,stride,-1};
    int direction=0;long long pos=0,total=0;
    for(long long i=0;i<bursts;++i){
        auto it=cells.find(pos);
        int old=it==cells.end()?0:it->second;
        direction=(direction+turn[old])&3;
        int value=next[old];
        if(value){if(it==cells.end())cells.emplace(pos,value);else it->second=value;total+=value==2;}
        else if(it!=cells.end())cells.erase(it);
        pos+=velocity[direction];
    }
    std::cout<<total<<'\n';
}
