// 2023 Day 5 Part 1: If You Give A Seed A Fertilizer
// Original story: https://adventofcode.com/2023/day/5
// Problem: Find minimum location from individual seeds.
// Approach: Apply first matching range translation per map stage, identity otherwise.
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
using U=std::uint64_t;using Span=std::pair<U,U>;using Rule=std::array<U,3>;
U add(U a,U b){if(a>std::numeric_limits<U>::max()-b)throw std::overflow_error("mapping endpoint");return a+b;}
int main(){
 std::ifstream in("input.txt");std::string line;std::getline(in,line);
 auto colon=line.find(':');if(colon==std::string::npos)throw std::runtime_error("missing seed header");
 std::istringstream head(line.substr(colon+1));std::vector<U> seeds;U x;
 while(head>>x)seeds.push_back(x);
 std::vector<std::vector<Rule>> stages;
 while(std::getline(in,line)){
  if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
  if(line.find(':')!=std::string::npos){stages.emplace_back();continue;}
  Rule a{};std::istringstream row(line);
  if(stages.empty()||!(row>>a[0]>>a[1]>>a[2]))throw std::runtime_error("invalid map");
  stages.back().push_back(a);
 }
 if(seeds.empty())throw std::runtime_error("no seeds");
 if(PART==1){
  for(const auto& stage:stages)for(U& v:seeds)for(const auto& a:stage)if(v>=a[1]&&v-a[1]<a[2]){v=add(a[0],v-a[1]);break;}
  std::cout<<*std::min_element(seeds.begin(),seeds.end())<<'\n';
 }else{
  if(seeds.size()%2)throw std::runtime_error("incomplete seed range");
  std::vector<Span> ranges;
  for(std::size_t i=0;i<seeds.size();i+=2)if(seeds[i+1])ranges.emplace_back(seeds[i],add(seeds[i],seeds[i+1]));
  for(const auto& stage:stages){
   auto pending=std::move(ranges); std::vector<Span> out;
   for(auto [d,s,n]:stage){
    std::vector<Span> rest;
    for(auto [lo,hi]:pending){
     U l=std::max(lo,s),r=std::min(hi,add(s,n));
     if(l>=r){rest.emplace_back(lo,hi);continue;}
     out.emplace_back(add(d,l-s),add(d,r-s));
     if(lo<l)rest.emplace_back(lo,l);
     if(r<hi)rest.emplace_back(r,hi);
    }
    pending=std::move(rest);
   }
   out.insert(out.end(),pending.begin(),pending.end());std::sort(out.begin(),out.end());
   ranges.clear();
   for(auto [lo,hi]:out){
    if(!ranges.empty()&&lo<=ranges.back().second)ranges.back().second=std::max(hi,ranges.back().second);
    else ranges.emplace_back(lo,hi);
   }
  }
  if(ranges.empty())throw std::runtime_error("no seeds in ranges");
  std::cout<<std::min_element(ranges.begin(),ranges.end())->first<<'\n';
 }
}
