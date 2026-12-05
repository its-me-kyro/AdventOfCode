// 2018 Day 3 Part 1: No Matter How You Slice It
// Original story: https://adventofcode.com/2018/day/3
// Problem: Count overlapping fabric squares.
// Approach: Increment grid coverage for each rectangle.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<array<int,5>>a;map<pair<int,int>,int>m;string l;while(getline(in,l)){for(char &c:l)if(!isdigit((unsigned char)c))c=' ';istringstream s(l);int id,x,y,w,h;if(!(s>>id>>x>>y>>w>>h))continue;a.push_back({id,x,y,w,h});for(int i=x;i<x+w;i++)for(int j=y;j<y+h;j++)m[{i,j}]++;}if(PART==1){int ans=0;for(auto [k,v]:m)ans+=v>1;cout<<ans<<'\n';}else for(auto [id,x,y,w,h]:a){bool ok=true;for(int i=x;i<x+w;i++)for(int j=y;j<y+h;j++)ok&=m[{i,j}]==1;if(ok){cout<<id<<'\n';return 0;}}
}
