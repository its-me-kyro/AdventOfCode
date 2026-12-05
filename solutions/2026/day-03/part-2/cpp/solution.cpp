// 2026 Day 3 Part 2: Foggy Forest
// Original story: https://adventofcode.com/2026/day/3
// Problem: Count squares including rotated ones.
// Approach: Enumerate pairs of trees as diagonals, rotate half-difference about midpoint, check integer corners and divide total by two.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<pair<int,int>>a;set<pair<int,int>>s;string l;int y=0;while(in>>l){for(int x=0;x<(int)l.size();x++)if(l[x]=='#'){a.push_back({x,y});s.insert({x,y});}y++;}long long ans=0;for(size_t i=0;i<a.size();i++)for(size_t j=i+1;j<a.size();j++){auto [x,y]=a[i];auto [u,v]=a[j];int dx=u-x,dy=v-y;if(PART==1){if(abs(dx)==abs(dy)&&dx&&dy&&s.count({x,v})&&s.count({u,y}))ans++;}else{int bx=x+u-dy,by=y+v+dx,cx=x+u+dy,cy=y+v-dx;if((bx|by|cx|cy)&1)continue;if(s.count({bx/2,by/2})&&s.count({cx/2,cy/2}))ans++;}}cout<<ans/2<<'\n';
}
