// 2024 Day 5 Part 2: Print Queue
// Original story: https://adventofcode.com/2024/day/5
// Problem: Fix invalid updates and sum their middle pages.
// Approach: Topologically sort induced precedence DAG for each invalid update.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <string>
#include <algorithm>
#include <stdexcept>
int main(){
 std::ifstream in("input.txt");std::set<std::pair<long long,long long>> rules;
 std::string line;
 while(std::getline(in,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  if(line.empty())break;
  auto bar=line.find('|');rules.emplace(std::stoll(line.substr(0,bar)),std::stoll(line.substr(bar+1)));
 }
 long long answer=0;
 while(std::getline(in,line)){
  if(line.empty()||line=="\r")continue;
  std::replace(line.begin(),line.end(),',',' ');
  std::istringstream values(line);std::vector<long long> order;std::map<long long,int> pos;
  for(long long v;values>>v;){
   if(pos.count(v))throw std::runtime_error("duplicate print page");
   pos[v]=order.size();order.push_back(v);
  }
  std::vector<std::vector<int>> links(order.size());std::vector<int> deg(order.size());
  bool correct=true;
  for(auto [u,v]:rules)if(pos.count(u)&&pos.count(v)){
   int i=pos[u],j=pos[v];links[i].push_back(j);deg[j]++;correct&=i<j;
  }
  if(correct){if(PART==1)answer+=order[order.size()/2];}
  else if(PART==2){
   std::priority_queue<int,std::vector<int>,std::greater<int>> ready;std::vector<long long> fixed;
   for(int i=0;i<(int)order.size();i++)if(!deg[i])ready.push(i);
   while(!ready.empty()){
    int i=ready.top();ready.pop();fixed.push_back(order[i]);
    for(int j:links[i])if(!--deg[j])ready.push(j);
   }
   if(fixed.size()!=order.size())throw std::runtime_error("cyclic rules for this update");
   answer+=fixed[fixed.size()/2];
  }
 }
 std::cout<<answer<<'\n';
}
