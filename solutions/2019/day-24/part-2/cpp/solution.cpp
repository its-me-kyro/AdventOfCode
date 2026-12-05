// 2019 Day 24 Part 2: Planet of Discord
// Original story: https://adventofcode.com/2019/day/24
// Problem: Count bugs after 200 recursive minutes.
// Approach: Maintain sparse depth-indexed grids with cross-level adjacency and excluded center.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>

using Point=std::array<int,3>;
constexpr std::array<std::array<int,2>,4> steps{{{-1,0},{1,0},{0,-1},{0,1}}};
unsigned next_flat(unsigned mask){
 unsigned out=0;
 for(int y=0;y<5;++y)for(int x=0;x<5;++x){
  int n=0;
  for(const auto& d:steps){
   int a=y+d[0],b=x+d[1];
   if(a>=0&&a<5&&b>=0&&b<5&&(mask&(1u<<(5*a+b))))++n;
  }
  const unsigned p=1u<<(5*y+x);
  if(n==1||(n==2&&!(mask&p)))out|=p;
 }
 return out;
}
int main(int argc,char** argv){
 int minutes=200;
 if(argc!=1){
  if(argc!=3||std::string(argv[1])!="--minutes")throw std::invalid_argument("expected --minutes N");
  std::size_t used=0;minutes=std::stoi(argv[2],&used);
  if(minutes<0||used!=std::string(argv[2]).size())throw std::invalid_argument("invalid minutes");
 }
 std::ifstream in("input.txt");if(!in)throw std::runtime_error("missing input.txt");
 std::set<Point> bugs;unsigned mask=0;
 std::string row;
 int y=0;
 while(std::getline(in,row)){
  if(!row.empty()&&row.back()=='\r') row.pop_back();
  if(row.empty())continue;
  if(y>=5||row.size()!=5||row.find_first_not_of(".#?")!=std::string::npos)throw std::invalid_argument("expected 5x5 bug grid");
  for(int x=0;x<5;++x)if(row[x]=='#'){
   mask|=1u<<(5*y+x);
   if(y!=2||x!=2)bugs.insert({0,y,x});
  }
  ++y;
 }
 if(y!=5)throw std::invalid_argument("expected 5x5 bug grid");
 if(PART==1){
  std::set<unsigned> seen;
  while(seen.insert(mask).second)mask=next_flat(mask);
  std::cout<<mask<<'\n';
  return 0;
 }
 for(int i=0;i<minutes;++i){
  std::map<Point,int> counts;
  for(const auto& p:bugs){
   const auto [z,a,b]=p;
   for(const auto& d:steps){
    int dy=d[0],dx=d[1],u=a+dy,v=b+dx;
    if(u<0||u==5||v<0||v==5)++counts[{z-1,2+dy,2+dx}];
    else if(u==2&&v==2){
     for(int j=0;j<5;++j)++counts[dy?Point{z+1,dy==1?0:4,j}:Point{z+1,j,dx==1?0:4}];
    }else ++counts[{z,u,v}];
   }
  }
  std::set<Point> next;
  for(const auto& [p,n]:counts)if(n==1||(n==2&&!bugs.count(p)))next.insert(p);
  bugs.swap(next);
 }
 std::cout<<bugs.size()<<'\n';
}
