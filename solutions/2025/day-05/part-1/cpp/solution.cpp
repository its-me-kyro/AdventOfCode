// 2025 Day 5 Part 1: Cafeteria
// Original story: https://adventofcode.com/2025/day/5
// Problem: Count available ingredient IDs falling in fresh ranges.
// Approach: Merge inclusive intervals and check each queried ID.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main(){ifstream in("input.txt");string s;vector<pair<long long,long long>> a,m;while(getline(in,s)){if(!s.empty()&&s.back()=='\r')s.pop_back();if(s.empty())break;auto k=s.find('-');a.emplace_back(stoll(s.substr(0,k)),stoll(s.substr(k+1)));}sort(a.begin(),a.end());for(auto [l,h]:a){if(!m.empty()&&l<=m.back().second+1)m.back().second=max(m.back().second,h);else m.emplace_back(l,h);}long long ans=0,x;if(PART==1){while(in>>x)for(auto [l,h]:m)if(l<=x&&x<=h){ans++;break;}}else for(auto [l,h]:m)ans+=h-l+1;cout<<ans<<'\n';}
