// 2021 Day 11 Part 1: Dumbo Octopus
// Original story: https://adventofcode.com/2021/day/11
// Problem: Count flashes in 100 steps.
// Approach: Increment all, queue cells above nine, propagate once per cell then reset flashed cells.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

int main(){
    constexpr int part=1;
    std::ifstream f("input.txt");
    if(!f)throw std::runtime_error("Cannot open input.txt");
    std::vector<int> grid;
    int w=0,h=0;
    for(std::string line;std::getline(f,line);){
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty())continue;
        if(!w)w=static_cast<int>(line.size());
        if(static_cast<int>(line.size())!=w)throw std::runtime_error("Ragged grid");
        for(char c:line){
            if(c<'0'||c>'9')throw std::runtime_error("Expected a digit");
            grid.push_back(c-'0');
        }
        ++h;
    }
    if(grid.empty())throw std::runtime_error("Empty grid");
    std::vector<std::vector<int>> neighbors(grid.size());
    for(int y=0;y<h;++y)for(int x=0;x<w;++x)
        for(int yy=std::max(0,y-1);yy<std::min(h,y+2);++yy)
            for(int xx=std::max(0,x-1);xx<std::min(w,x+2);++xx)
                if(yy!=y||xx!=x)neighbors[y*w+x].push_back(yy*w+xx);
    std::set<std::vector<int>> seen;
    unsigned long long total=0;
    for(unsigned long long step=1;part==2||step<=100;++step){
        if(part==2&&!seen.insert(grid).second){std::cout<<-1<<'\n';return 0;}
        std::vector<int> queue;
        for(std::size_t i=0;i<grid.size();++i)if(++grid[i]==10)queue.push_back(static_cast<int>(i));
        for(std::size_t j=0;j<queue.size();++j)
            for(int i:neighbors[queue[j]])if(++grid[i]==10)queue.push_back(i);
        for(int i:queue)grid[i]=0;
        total+=queue.size();
        if(part==2&&queue.size()==grid.size()){std::cout<<step<<'\n';return 0;}
    }
    std::cout<<total<<'\n';
}
