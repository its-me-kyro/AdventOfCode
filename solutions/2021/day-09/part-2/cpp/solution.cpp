// 2021 Day 9 Part 2: Smoke Basin
// Original story: https://adventofcode.com/2021/day/9
// Problem: Multiply three largest basin sizes.
// Approach: Flood-fill connected non-nine cells under puzzle basin assumptions.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    std::ifstream in("input.txt");
    std::string line,grid;
    std::size_t width=0;
    while(std::getline(in,line)) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty()) throw std::runtime_error("Empty grid row");
        if(width==0)width=line.size();
        if(width!=line.size()||line.find_first_not_of("0123456789")!=std::string::npos)
            throw std::runtime_error("Expected rectangular digit grid");
        grid+=line;
    }
    if(grid.empty()) throw std::runtime_error("Empty grid");
    const auto adj=[&](std::size_t i) {
        std::array<std::size_t,4> neighbors{grid.size(),grid.size(),grid.size(),grid.size()};
        if(i>=width) neighbors[0]=i-width;
        if(i+width<grid.size()) neighbors[1]=i+width;
        if(i%width) neighbors[2]=i-1;
        if(i%width+1<width)neighbors[3]=i+1;
        return neighbors;
    };
    std::vector<bool> low(grid.size(),true);
    std::size_t risk=0;
    for(std::size_t i=0;i<grid.size();++i) {
        for(auto n:adj(i))if(n<grid.size()&&grid[n]<=grid[i])low[i]=false;
        if(low[i])risk+=1+grid[i]-'0';
    }
    if(PART==1){std::cout<<risk<<'\n';return 0;}
    std::vector<bool> seen(grid.size());
    std::vector<std::size_t> sizes;
    // Puzzle-domain non-nine components each have one strict low.
    for(std::size_t i=0;i<grid.size();++i) {
        if(seen[i]||grid[i]=='9')continue;
        std::vector<std::size_t> stack{i};
        seen[i]=true;std::size_t count=0,minima=0;
        while(!stack.empty()) {
            auto p=stack.back();stack.pop_back();++count;minima+=low[p];
            for(auto n:adj(p)) if(n<grid.size()&&!seen[n]&&grid[n]!='9') {
                seen[n]=true;stack.push_back(n);
            }
        }
        if(minima!=1)throw std::runtime_error("Non-nine region does not contain one strict low point");
        sizes.push_back(count);
    }
    if(sizes.size()<3)throw std::runtime_error("Need at least three basins");
    std::sort(sizes.begin(),sizes.end());
    auto n=sizes.size();
    std::cout<<sizes[n-1]*sizes[n-2]*sizes[n-3]<<'\n';
}
