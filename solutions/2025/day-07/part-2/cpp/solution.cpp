// 2025 Day 7 Part 2: Laboratories
// Original story: https://adventofcode.com/2025/day/7
// Problem: Count quantum timelines.
// Approach: Propagate integer multiplicities instead of sets; each splitter distributes its count to both successors.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main(){ifstream in("input.txt");string row;getline(in,row);map<int,unsigned long long>b{{(int)row.find('S'),1}};unsigned long long done=0,splits=0;while(getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();if(row.empty())continue;map<int,unsigned long long>n;auto add=[&](int c,unsigned long long v){if(c<0||c>=(int)row.size())done+=v;else n[c]+=v;};for(auto [c,v]:b){if(c>=0&&c<(int)row.size()&&row[c]=='^'){splits++;add(c-1,v);add(c+1,v);}else add(c,v);}b=move(n);}for(auto [c,v]:b)done+=v;cout<<(PART==1?splits:done)<<'\n';}
