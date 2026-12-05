// 2023 Day 4 Part 1: Scratchcards
// Original story: https://adventofcode.com/2023/day/4
// Problem: Sum points from matching numbers.
// Approach: Intersect winning/owned sets; score 2^(matches-1) for positive matches.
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
using U=std::uint64_t;
U plus(U a,U b){if(a>std::numeric_limits<U>::max()-b)throw std::overflow_error("card count");return a+b;}
std::set<int> nums(const std::string& s){std::istringstream in(s);std::set<int> r;int x;while(in>>x)r.insert(x);return r;}
int main(){
 std::ifstream in("input.txt"); std::string line; std::vector<std::size_t> m;
 while(std::getline(in,line)){
  if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
  auto a=line.find(':'),b=line.find('|');
  if(a==std::string::npos||b==std::string::npos||a>b)throw std::runtime_error("invalid card");
  auto w=nums(line.substr(a+1,b-a-1)), h=nums(line.substr(b+1));
  std::size_t n=0;for(int x:h)n+=w.count(x);m.push_back(n);
 }
 U ans=0;
 if(PART==1){for(auto n:m)if(n){if(n>64)throw std::overflow_error("card points");ans=plus(ans,U{1}<<(n-1));}}
 else {
  std::vector<U> c(m.size(),1);
  for(std::size_t i=0;i<m.size();++i){
   ans=plus(ans,c[i]);
   for(std::size_t d=1;d<=m[i]&&d<m.size()-i;++d)c[i+d]=plus(c[i+d],c[i]);
  }
 }
 std::cout<<ans<<'\n';
}
