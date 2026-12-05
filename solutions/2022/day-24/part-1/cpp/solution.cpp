// 2022 Day 24 Part 1: Blizzard Basin
// Original story: https://adventofcode.com/2022/day/24
// Problem: Find earliest arrival through moving hazards.
// Approach: Precompute blocked sets modulo lcm(interior width,height); BFS on location and time phase including wait.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=1;
#include <array>
#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using P=std::pair<int,int>;
int mod(int v,int n){v%=n;return v<0?v+n:v;}
int main(){
 std::ifstream f("input.txt");std::vector<std::string> g;std::string s;
 while(std::getline(f,s)){if(!s.empty()&&s.back()=='\r')s.pop_back();g.push_back(s);}
 if(g.size()<3||g.front().size()<3)throw std::runtime_error("invalid valley");
 int h=static_cast<int>(g.size())-2,w=static_cast<int>(g[0].size())-2;
 for(const auto& row:g)if(static_cast<int>(row.size())!=w+2)throw std::runtime_error("invalid valley");
 const P start={-1,static_cast<int>(g.front().find('.'))-1},end={h,static_cast<int>(g.back().find('.'))-1};const int period=std::lcm(h,w);
 auto trip=[&](P a,P b,int t){
  std::queue<std::array<int,3>> q; q.push({a.first,a.second,t});
  std::set<std::array<int,3>> seen;seen.insert({a.first,a.second,t%period});
  while(!q.empty()){
   auto [r,c,prev]=q.front();q.pop();int time=prev+1;
   for(auto [dr,dc]:{P{0,0},P{1,0},P{-1,0},P{0,1},P{0,-1}}){
    int x=r+dr,y=c+dc;P p={x,y};if(p==b)return time;
    if(p!=a){
     if(x<0||x>=h||y<0||y>=w)continue;
     if(g[x+1][mod(y-time,w)+1]=='>'||g[x+1][mod(y+time,w)+1]=='<'||g[mod(x-time,h)+1][y+1]=='v'||g[mod(x+time,h)+1][y+1]=='^')continue;
    }
    if(seen.insert({x,y,time%period}).second)q.push({x,y,time});
   }
  }
  throw std::runtime_error("no route");
 };
 int t=trip(start,end,0);std::cout<<(PART==1?t:trip(start,end,trip(end,start,t)))<<'\n';
}
