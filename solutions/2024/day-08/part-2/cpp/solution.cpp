// 2024 Day 8 Part 2: Resonant Collinearity
// Original story: https://adventofcode.com/2024/day/8
// Problem: Count resonant antinodes along pair harmonics.
// Approach: Reduce the pair difference by the gcd to obtain the integer line step. Visit in-bounds points in both directions, including antennas, and deduplicate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <utility>
#include <set>
#include <numeric>
int main(){
 std::ifstream in("input.txt");std::vector<std::string> g;
 for(std::string line;std::getline(in,line);){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  if(!line.empty())g.push_back(line);
 }
 if(g.empty()){std::cout<<0<<'\n';return 0;}
 int h=g.size(),w=g[0].size();std::map<char,std::vector<std::pair<int,int>>> groups;std::set<std::pair<int,int>> nodes;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(g[y][x]!='.')groups[g[y][x]].emplace_back(y,x);
 auto mark=[&](int y,int x,int dy,int dx){
  if(PART==1){y+=dy;x+=dx;}
  while(y>=0&&y<h&&x>=0&&x<w){nodes.emplace(y,x);if(PART==1)break;y+=dy;x+=dx;}
 };
 for(const auto& group:groups){
  const auto& a=group.second;
  for(std::size_t i=0;i<a.size();i++)for(std::size_t j=i+1;j<a.size();j++){
   auto [y,x]=a[i];auto [v,u]=a[j];int dy=v-y,dx=u-x;
   if(PART==2){int div=std::gcd(dy,dx);dy/=div;dx/=div;}
   mark(y,x,-dy,-dx);if(PART==1)mark(v,u,dy,dx);else mark(y,x,dy,dx);
  }
 }
 std::cout<<nodes.size()<<'\n';
}
