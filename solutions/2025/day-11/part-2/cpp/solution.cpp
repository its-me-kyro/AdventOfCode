// 2025 Day 11 Part 2: Reactor
// Original story: https://adventofcode.com/2025/day/11
// Problem: Count paths from svr to out visiting dac and fft.
// Approach: DP with two-bit visited mask; accept out only when both flags set.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main(){ifstream in("input.txt");string s;map<string,vector<string>>g;while(getline(in,s)){if(s.empty())continue;auto i=s.find(':');string a=s.substr(0,i),b;istringstream ss(s.substr(i+1));while(ss>>b)g[a].push_back(b);}map<pair<string,int>,unsigned long long>memo;function<unsigned long long(string,int)>count=[&](string v,int m)->unsigned long long{if(v=="dac")m|=1;if(v=="fft")m|=2;if(v=="out")return PART==1||m==3;auto k=make_pair(v,m);if(memo.count(k))return memo[k];unsigned long long n=0;for(auto &w:g[v])n+=count(w,m);return memo[k]=n;};cout<<count(PART==1?"you":"svr",0)<<'\n';}
