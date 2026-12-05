// 2023 Day 9 Part 1: Mirage Maintenance
// Original story: https://adventofcode.com/2023/day/9
// Problem: Sum extrapolated next sequence values.
// Approach: Build finite difference rows until zero, sum last values upward.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
constexpr int PART=1;
using I=std::int64_t;
I add(I a,I b){if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))throw std::overflow_error("sum");return a+b;}
I sub(I a,I b){if((b>0&&a<std::numeric_limits<I>::min()+b)||(b<0&&a>std::numeric_limits<I>::max()+b))throw std::overflow_error("difference");return a-b;}
int main(){
 std::ifstream in("input.txt");std::string line;I ans=0;
 while(std::getline(in,line)){
  std::istringstream row(line);std::vector<I>a,k;I x;
  while(row>>x)a.push_back(x);
  while(!a.empty()){
   k.push_back(PART==1?a.back():a.front());
   if(std::all_of(a.begin(),a.end(),[](I z){return z==0;}))break;
   for(std::size_t i=1;i<a.size();++i)a[i-1]=sub(a[i],a[i-1]);
   a.pop_back();
  }
  x=0;for(auto i=k.rbegin();i!=k.rend();++i)x=PART==1?add(*i,x):sub(*i,x);
  ans=add(ans,x);
 }
 std::cout<<ans<<'\n';
}
