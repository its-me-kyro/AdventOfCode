// 2020 Day 24 Part 1: Lobby Layout
// Original story: https://adventofcode.com/2020/day/24
// Problem: Count black hex tiles after flips.
// Approach: Parse directions in axial coordinates and toggle membership.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
map<string,pair<int,int>>ds={{"e",{1,0}},{"w",{-1,0}},{"ne",{1,-1}},{"nw",{0,-1}},{"se",{0,1}},{"sw",{-1,1}}};set<pair<int,int>>a;string l;while(in>>l){int x=0,y=0;for(size_t i=0;i<l.size();){int n=l[i]=='n'||l[i]=='s'?2:1;auto [dx,dy]=ds.at(l.substr(i,n));x+=dx;y+=dy;i+=n;}auto k=make_pair(x,y);if(!a.erase(k))a.insert(k);}if(PART==2)for(int t=0;t<100;t++){map<pair<int,int>,int>m;for(auto [x,y]:a)for(auto [k,d]:ds)m[{x+d.first,y+d.second}]++;set<pair<int,int>>b;for(auto [k,n]:m)if(n==2||(n==1&&a.count(k)))b.insert(k);a=move(b);}cout<<a.size()<<'\n';
}
