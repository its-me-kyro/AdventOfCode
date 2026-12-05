// 2022 Day 23 Part 1: Unstable Diffusion
// Original story: https://adventofcode.com/2022/day/23
// Problem: Count empty ground after ten rounds of elf moves.
// Approach: Propose moves by rotating direction priorities, cancel contested targets, update simultaneously.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=1;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
using P=std::pair<int,int>;
int main(){
 std::ifstream f("input.txt");std::set<P> elves;std::string line;
 for(int r=0;std::getline(f,line);r++)for(int c=0;c<static_cast<int>(line.size());c++)if(line[c]=='#')elves.emplace(r,c);
 if(elves.empty())throw std::runtime_error("no elves");
 const P g[4][3]={{{-1,0},{-1,-1},{-1,1}},{{1,0},{1,-1},{1,1}},{{0,-1},{-1,-1},{1,-1}},{{0,1},{-1,1},{1,1}}};int rounds=0;
 while(PART==2||rounds<10){
  std::map<P,P> p;std::map<P,int> count;
  for(auto [r,c]:elves){
   bool touching=false;
   for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)if((a||b)&&elves.count({r+a,c+b}))touching=true;
   if(!touching)continue;
   for(int k=0;k<4;k++){
    const auto& group=g[(rounds+k)%4];
    bool free=true;for(auto [a,b]:group)if(elves.count({r+a,c+b}))free=false;
    if(free){P q={r+group[0].first,c+group[0].second};p[{r,c}]=q;++count[q];break;}
   }
  }
  int moved=0;for(const auto& [a,b]:p)if(count[b]==1){elves.erase(a);elves.insert(b);++moved;}
  ++rounds;if(PART==2&&!moved)break;
 }
 if(PART==2){std::cout<<rounds<<'\n';return 0;}
 int r1=elves.begin()->first,r2=r1,c1=elves.begin()->second,c2=c1;
 for(auto [r,c]:elves){r1=std::min(r1,r);r2=std::max(r2,r);c1=std::min(c1,c);c2=std::max(c2,c);}
 std::cout<<(static_cast<long long>(r2-r1+1)*(c2-c1+1)-static_cast<long long>(elves.size()))<<'\n';
}
