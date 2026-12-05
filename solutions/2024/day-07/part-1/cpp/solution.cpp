// 2024 Day 7 Part 1: Bridge Repair
// Original story: https://adventofcode.com/2024/day/7
// Problem: Sum targets reachable with left-to-right addition/multiplication.
// Approach: DFS or DP over index and accumulator, respecting order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
using U=std::uint64_t;
U parse(const std::string&s){
 if(s.empty()||s.find_first_not_of("0123456789")!=std::string::npos)throw std::runtime_error("expected nonnegative integers");
 return std::stoull(s);
}
std::string add(std::string a,std::string b){
 std::string out;int carry=0,i=a.size(),j=b.size();
 while(i||j||carry){int z=carry+(i?a[--i]-'0':0)+(j?b[--j]-'0':0);out.push_back('0'+z%10);carry=z/10;}
 std::reverse(out.begin(),out.end());return out;
}
int main(){
 std::ifstream in("input.txt");std::string line,total="0";
 while(std::getline(in,line)){
  if(line.empty())continue;
  auto colon=line.find(':');U goal=parse(line.substr(0,colon));
  std::istringstream values(line.substr(colon+1));std::vector<U> nums;
  for(std::string s;values>>s;)nums.push_back(parse(s));
  if(nums.empty())throw std::runtime_error("missing operands");
  std::vector<std::unordered_map<U,bool>> memo(nums.size());
  std::function<bool(int,U)> fits=[&](int i,U t){
   U n=nums[i];if(i==0)return t==n;
   if(!n&&!t)return true;
   auto it=memo[i].find(t);if(it!=memo[i].end())return it->second;
   bool ok=(t>=n&&fits(i-1,t-n))||(n&&t%n==0&&fits(i-1,t/n));
   if(!ok&&PART==2&&t>=n){
    auto digits=std::to_string(n).size();U scale=1;
    for(std::size_t k=0;k<digits;k++){
     if(scale>std::numeric_limits<U>::max()/10){scale=0;break;}scale*=10;
    }
    if(scale){if(t%scale==n)ok=fits(i-1,t/scale);}
    else if(t==n)ok=fits(i-1,0);
   }
   return memo[i][t]=ok;
  };
  if(fits(int(nums.size())-1,goal))total=add(total,std::to_string(goal));
 }
 std::cout<<total<<'\n';
}
