// 2021 Day 25 Part 1: Sea Cucumber
// Original story: https://adventofcode.com/2021/day/25
// Problem: Find first step with no movement.
// Approach: Simulate east moves synchronously then south moves, wrapping boundaries.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
int main(){
 ifstream in("input.txt");if(!in)throw runtime_error("cannot open input.txt");
 vector<string> g;string line;
 while(getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(!line.empty())g.push_back(line);}
 if(g.empty())throw runtime_error("bad grid");
 size_t h=g.size(),w=g[0].size();
 for(const auto& row:g)if(row.size()!=w||row.find_first_not_of(".>v")!=string::npos)throw runtime_error("bad grid");
 for(long long step=1;;++step){
  bool moved=false;
  for(char c:{'>','v'}){
   auto t=g;
   for(size_t y=0;y<h;++y)for(size_t x=0;x<w;++x)if(g[y][x]==c){
    size_t a=(y+(c=='v'))%h,b=(x+(c=='>'))%w;
    if(g[a][b]=='.'){t[y][x]='.';t[a][b]=c;moved=true;}
   }
   g.swap(t);
  }
  if(!moved){cout<<step<<'\n';break;}
 }
}
