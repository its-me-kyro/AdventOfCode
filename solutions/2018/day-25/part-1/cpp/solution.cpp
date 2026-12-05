// 2018 Day 25 Part 1: Four-Dimensional Adventure
// Original story: https://adventofcode.com/2018/day/25
// Problem: Count constellations of 4D points.
// Approach: Union pairs with Manhattan distance at most three, count roots.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main(){
 ifstream in("input.txt");string line;vector<array<long long,4>> p;
 while(getline(in,line)){if(line.empty())continue;replace(line.begin(),line.end(),',',' ');istringstream s(line);array<long long,4>a{};
  if(!(s>>a[0]>>a[1]>>a[2]>>a[3]))throw runtime_error("bad point");
  p.push_back(a);
 }
 vector<size_t> parent(p.size());iota(parent.begin(),parent.end(),0);
 auto get=[&](size_t i){while(i!=parent[i]){parent[i]=parent[parent[i]];i=parent[i];}return i;};
 for(size_t i=0;i<p.size();i++)for(size_t j=0;j<i;j++){unsigned long long d=0;
  for(int k=0;k<4&&d<=3;k++){auto lo=min(p[i][k],p[j][k]),hi=max(p[i][k],p[j][k]);d+=min(4ULL,static_cast<unsigned long long>(hi)-static_cast<unsigned long long>(lo));}
  if(d<=3)parent[get(i)]=get(j);
 }
 size_t count=0;for(size_t i=0;i<p.size();i++)count+=get(i)==i;cout<<count<<'\n';
}
