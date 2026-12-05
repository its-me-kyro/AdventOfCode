// 2022 Day 8 Part 2: Treetop Tree House
// Original story: https://adventofcode.com/2022/day/8
// Problem: Find maximum scenic score.
// Approach: Compute viewing distance in each direction to first equal-or-higher tree; multiply.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=2;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
int main(){
    std::ifstream in("input.txt");if(!in) throw std::runtime_error("Missing input.txt");
    std::vector<std::string> g;std::string r;
    while(in>>r) g.push_back(r);
    if(g.empty()) throw std::runtime_error("Missing grid");
    const auto h=g.size(),w=g[0].size();
    for(const auto& row:g) if(row.size()!=w||row.find_first_not_of("0123456789")!=std::string::npos)
        throw std::runtime_error("Expected rectangular digit grid");
    std::vector<std::vector<unsigned long long>> scores(h,std::vector<unsigned long long>(w,1));
    std::vector<std::vector<bool>> visible(h,std::vector<bool>(w,false));
    auto scan=[&](std::size_t len,auto coord){
        std::vector<std::pair<std::size_t,char>> stack;
        for(std::size_t i=0;i<len;++i){
            auto [x,y]=coord(i);const auto z=g[y][x];
            while(!stack.empty()&&stack.back().second<z) stack.pop_back();
            if(stack.empty()){visible[y][x]=true;scores[y][x]*=i;}
            else scores[y][x]*=i-stack.back().first;
            stack.emplace_back(i,z);
        }
    };
    for(std::size_t y=0;y<h;++y){
        scan(w,[&](auto i){return std::make_pair(i,y);});scan(w,[&](auto i){return std::make_pair(w-1-i,y);});
    }
    for(std::size_t x=0;x<w;++x){
        scan(h,[&](auto i){return std::make_pair(x,i);});scan(h,[&](auto i){return std::make_pair(x,h-1-i);});
    }
    unsigned long long count=0,best=0;
    for(std::size_t y=0;y<h;++y)for(std::size_t x=0;x<w;++x){count+=visible[y][x];best=std::max(best,scores[y][x]);}
    std::cout<<(PART==1?count:best)<<'\n';
}
