// 2023 Day 7 Part 2: Camel Cards
// Original story: https://adventofcode.com/2023/day/7
// Problem: Treat J as joker for category and lowest rank for tie breaks.
// Approach: Add joker count to largest other group (all jokers special) then classify.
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
constexpr int PART=2;
using U=std::uint64_t;
int main(){
 std::ifstream in("input.txt");std::string hand;U bid;
 const std::string order=PART==1?"23456789TJQKA":"J23456789TQKA";
 std::vector<std::pair<std::array<int,10>,U>> rows;
 while(in>>hand>>bid){
  if(hand.size()!=5)throw std::runtime_error("invalid hand");
  std::map<char,int> cnt;std::array<int,10> k{};
  for(std::size_t i=0;i<5;++i){
   auto p=order.find(hand[i]);if(p==std::string::npos)throw std::runtime_error("invalid card");
   k[5+i]=static_cast<int>(p);++cnt[hand[i]];
  }
  int j=0;if(PART==2){j=cnt['J'];cnt.erase('J');}
  std::size_t i=0;for(auto entry:cnt)k[i++]=entry.second;
  std::sort(k.begin(),k.begin()+5,[](int a,int b){return a>b;});k[0]+=j;
  rows.emplace_back(k,bid);
 }
 std::stable_sort(rows.begin(),rows.end(),[](const auto& a,const auto& b){return a.first<b.first;});
 U ans=0,max=std::numeric_limits<U>::max();
 for(std::size_t i=0;i<rows.size();++i){
  U b=rows[i].second,rank=i+1;
  if(b>(max-ans)/rank)throw std::overflow_error("winnings");
  ans+=b*rank;
 }
 std::cout<<ans<<'\n';
}
