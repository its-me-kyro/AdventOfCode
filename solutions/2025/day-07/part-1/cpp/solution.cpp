// 2025 Day 7 Part 1: Laboratories
// Original story: https://adventofcode.com/2025/day/7
// Problem: Count beam splits through tachyon manifold.
// Approach: Track reachable beam columns row by row; at splitter branch left/right and count split once per reached splitter.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main(){ifstream in("input.txt");string row;getline(in,row);map<int,unsigned long long>b{{(int)row.find('S'),1}};unsigned long long done=0,splits=0;while(getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();if(row.empty())continue;map<int,unsigned long long>n;auto add=[&](int c,unsigned long long v){if(c<0||c>=(int)row.size())done+=v;else n[c]+=v;};for(auto [c,v]:b){if(c>=0&&c<(int)row.size()&&row[c]=='^'){splits++;add(c-1,v);add(c+1,v);}else add(c,v);}b=move(n);}for(auto [c,v]:b)done+=v;cout<<(PART==1?splits:done)<<'\n';}
