// 2018 Day 20 Part 1: A Regular Map
// Original story: https://adventofcode.com/2018/day/20
// Problem: Find farthest room distance from regex route.
// Approach: Parse branches using stack of start/end position sets, add undirected doors.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main(int argc,char**argv){
 ifstream in("input.txt");string route;in>>route;
 if(route.size()<2||route.front()!='^'||route.back()!='$')throw runtime_error("missing route anchors");
 using P=pair<int,int>;using S=set<P>;
 map<P,S> g;vector<pair<S,S>> stack;S current{{0,0}};
 map<char,P> move{{'N',{0,-1}},{'S',{0,1}},{'E',{1,0}},{'W',{-1,0}}};
 for(char c:route.substr(1,route.size()-2)){
  if(move.count(c)){auto [dx,dy]=move.at(c);S next;for(auto p:current){P n{p.first+dx,p.second+dy};g[p].insert(n);g[n].insert(p);next.insert(n);}current=std::move(next);}
  else if(c=='(')stack.emplace_back(current,S{});
  else if(c=='|'&&!stack.empty()){auto& [start,end]=stack.back();end.insert(current.begin(),current.end());current=start;}
  else if(c==')'&&!stack.empty()){auto&end=stack.back().second;end.insert(current.begin(),current.end());current=std::move(end);stack.pop_back();}
  else throw runtime_error("bad route token");
 }
 if(!stack.empty())throw runtime_error("unclosed group");
 int threshold=argc==3&&string(argv[1])=="--threshold"?stoi(argv[2]):1000;
 P start{0,0};queue<P> q;q.push(start);map<P,int> d{{start,0}};
 int far=0,count=0;
 while(!q.empty()){const auto p=q.front();q.pop();int n=d[p];far=max(far,n);count+=n>=threshold;
  for(auto v:g[p])if(d.emplace(v,n+1).second)q.push(v);
 }
 cout<<(PART==1?far:count)<<'\n';
}
