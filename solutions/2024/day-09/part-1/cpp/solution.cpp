// 2024 Day 9 Part 1: Disk Fragmenter
// Original story: https://adventofcode.com/2024/day/9
// Problem: Find checksum after moving individual blocks left.
// Approach: Expand disk runs, two pointers swap rightmost file block into leftmost gap.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <queue>
#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
using U=std::uint64_t;
void add(U& total,U a,U b){
 if(a&&b>(std::numeric_limits<U>::max()-total)/a)throw std::overflow_error("checksum exceeds uint64");
 total+=a*b;
}
int main(){
 std::ifstream in("input.txt");std::string s;in>>s;
 std::vector<std::pair<U,int>> files,gaps;U p=0,total=0;
 for(std::size_t i=0;i<s.size();i++){
  int n=s[i]-'0';
  if(i%2==0)files.emplace_back(p,n);
  else if(n){
   if(!gaps.empty()&&gaps.back().first+gaps.back().second==p)gaps.back().second+=n;
   else gaps.emplace_back(p,n);
  }p+=n;
 }
 if(PART==1){
  std::vector<int> disk(p,-1);
  for(std::size_t i=0;i<files.size();i++){
   auto [a,n]=files[i];std::fill(disk.begin()+a,disk.begin()+a+n,static_cast<int>(i));
  }
  if(!disk.empty()){
   std::size_t l=0,r=disk.size()-1;
   while(l<r){
    if(disk[l]>=0)l++;
    else if(disk[r]<0)r--;
    else{disk[l++]=disk[r];disk[r--]=-1;}
   }
  }
  for(std::size_t i=0;i<disk.size();i++)if(disk[i]>=0)add(total,i,disk[i]);
 }else{
  using E=std::pair<U,std::size_t>;
  std::vector<std::priority_queue<E,std::vector<E>,std::greater<E>>> qs(10);
  auto publish=[&](std::size_t i){
   auto [a,n]=gaps[i];for(int k=1;k<=std::min(n,9);k++)qs[k].emplace(a,i);
  };
  for(std::size_t i=0;i<gaps.size();i++)publish(i);
  for(std::size_t f=files.size();f-->0;){
   auto [start,n]=files[f];if(!n)continue;auto& q=qs[n];
   while(!q.empty()&&(gaps[q.top().second].first!=q.top().first||gaps[q.top().second].second<n))q.pop();
   if(!q.empty()&&q.top().first<start){
    auto [a,i]=q.top();q.pop();files[f].first=a;gaps[i].first+=n;gaps[i].second-=n;publish(i);
   }
  }
  for(std::size_t i=0;i<files.size();i++){
   auto [a,n]=files[i];for(int j=0;j<n;j++)add(total,i,a+j);
  }
 }
 std::cout<<total<<'\n';
}
