// 2023 Day 22 Part 1: Sand Slabs
// Original story: https://adventofcode.com/2023/day/22
// Problem: Count bricks safely removable after settling.
// Approach: Sort by bottom z, drop to highest overlapping support, build support graph.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
constexpr int part=1;
using Brick=array<long long,6>;
int main(){
 ifstream in("input.txt");vector<Brick> bricks;string row;
 while(getline(in,row)){
  if(row.find_first_not_of(" \t\r")==string::npos)continue;
  for(char &c:row)if(c==','||c=='~')c=' ';
  istringstream s(row);Brick b{};
  for(auto &x:b)if(!(s>>x))throw runtime_error("invalid brick");
  string extra;if(s>>extra)throw runtime_error("invalid brick");
  int axes=0;for(int i=0;i<3;++i){if(b[i]>b[i+3])swap(b[i],b[i+3]);axes+=b[i]!=b[i+3];}
  if(axes>1||b[2]<1)throw runtime_error("invalid brick");
  bricks.push_back(b);
 }
 stable_sort(bricks.begin(),bricks.end(),[](const Brick&a,const Brick&b){return a[2]<b[2];});
 vector<array<long long,5>> laid;vector<int> supports;vector<vector<int>> supported(bricks.size());
 for(size_t i=0;i<bricks.size();++i){
  auto [x1,y1,z1,x2,y2,z2]=bricks[i];
  long long floor=0;vector<int> touch;
  for(size_t j=0;j<laid.size();++j){
   auto [a,b,c,d,top]=laid[j];
   if(x1<=c&&a<=x2&&y1<=d&&b<=y2){
    if(top>floor){floor=top;touch.clear();}
    if(top==floor)touch.push_back(j);
   }
  }
  if(floor>=z1)throw runtime_error("overlapping input bricks");
  laid.push_back({x1,y1,x2,y2,floor+1+(z2-z1)});supports.push_back(touch.size());
  for(int j:touch)supported[j].push_back(i);
 }
 if(part==1){
  cout<<count_if(supported.begin(),supported.end(),[&](const vector<int>& kids){
   return all_of(kids.begin(),kids.end(),[&](int k){return supports[k]>1;});
  })<<'\n';
 }else{
  unsigned long long total=0;
  for(size_t i=0;i<bricks.size();++i){
   auto left=supports;vector<int> fallen{int(i)};
   for(size_t it=0;it<fallen.size();++it)for(int k:supported[fallen[it]])
    if(--left[k]==0)fallen.push_back(k);
   total+=fallen.size()-1;
  }
  cout<<total<<'\n';
 }
}
