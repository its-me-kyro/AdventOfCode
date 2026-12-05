// 2017 Day 19 Part 1: A Series of Tubes
// Original story: https://adventofcode.com/2017/day/19
// Problem: Collect letters along diagram path.
// Approach: Follow straight until plus junction, then choose valid perpendicular path.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <cctype>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
int main(){
 std::ifstream in("input.txt");std::vector<std::string> grid;std::string line;
 while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();grid.push_back(line);}
 auto get=[&](int x,int y){
   if(y<0||static_cast<std::size_t>(y)>=grid.size()||x<0||static_cast<std::size_t>(x)>=grid[y].size())return ' ';
   return grid[y][x];
 };
 int x=static_cast<int>(grid.at(0).find('|')),y=0,dx=0,dy=1,steps=0;std::string letters;
 for(char c;(c=get(x,y))!=' ';x+=dx,y+=dy){
  ++steps;
  if(std::isalpha(static_cast<unsigned char>(c)))letters+=c;
  if(c=='+'){
    std::vector<std::pair<int,int>> dirs;
    if(get(x-dy,y+dx)!=' ')dirs.emplace_back(-dy,dx);
    if(get(x+dy,y-dx)!=' ')dirs.emplace_back(dy,-dx);
    if(dirs.empty())break;
    if(dirs.size()!=1)throw std::runtime_error("Ambiguous turn");
    dx=dirs[0].first;dy=dirs[0].second;
  }
 }
 if(PART==1)std::cout<<letters<<'\n';else std::cout<<steps<<'\n';
}
