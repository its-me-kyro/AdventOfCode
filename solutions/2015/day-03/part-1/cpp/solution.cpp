// 2015 Day 3 Part 1: Perfectly Spherical Houses in a Vacuum
// Original story: https://adventofcode.com/2015/day/3
// Problem: Count houses visited by Santa.
// Approach: Walk grid from origin and insert positions in a set.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s; in>>s; pair<int,int> pos[2]{}; set<pair<int,int>> visited{{0,0}};
for(size_t i=0;i<s.size();i++){auto &p=pos[PART==1?0:i%2];if(s[i]=='^')++p.second;else if(s[i]=='v')--p.second;else if(s[i]=='>')++p.first;else if(s[i]=='<')--p.first;visited.insert(p);}cout<<visited.size()<<'\n';
}
