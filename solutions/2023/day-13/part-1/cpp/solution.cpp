// 2023 Day 13 Part 1: Point of Incidence
// Original story: https://adventofcode.com/2023/day/13
// Problem: Find reflection scores across rows or columns.
// Approach: Compare mirrored row/column pairs at every split; accept zero mismatches.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using Grid=std::vector<std::string>;
std::vector<int> axes(const Grid& g,int allowed){
    std::vector<int> res;
    for(int at=1;at<static_cast<int>(g.size());++at){
        int n=0;
        for(int a=at-1,b=at;a>=0&&b<static_cast<int>(g.size())&&n<=allowed;--a,++b)
            for(std::size_t x=0;x<g[a].size();++x)n+=g[a][x]!=g[b][x];
        if(n==allowed)res.push_back(at);
    }
    return res;
}
long long score(const Grid& g,int allowed){
    Grid trans(g[0].size(),std::string(g.size(),'.'));
    for(std::size_t y=0;y<g.size();++y)for(std::size_t x=0;x<g[y].size();++x)trans[x][y]=g[y][x];
    auto a=axes(g,allowed),b=axes(trans,allowed);
    if(a.size()+b.size()!=1)throw std::runtime_error("expected one reflection");
    return !a.empty()?100LL*a[0]:b[0];
}
int main(){
    constexpr int part=1;
    std::ifstream in("input.txt");std::string line;Grid g;long long total=0;
    while(std::getline(in,line)){
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(!line.empty())g.push_back(line);
        else if(!g.empty()){total+=score(g,part-1);g.clear();}
    }
    if(!g.empty())total+=score(g,part-1);
    std::cout<<total<<'\n';
}
