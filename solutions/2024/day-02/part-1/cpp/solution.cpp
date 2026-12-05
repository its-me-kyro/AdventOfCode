// 2024 Day 2 Part 1: Red-Nosed Reports
// Original story: https://adventofcode.com/2024/day/2
// Problem: Count reports with monotonic differences of magnitude 1–3.
// Approach: Compute consecutive differences and check all in 1..3 or -3..-1.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
auto safe=[](const vector<int>&a){bool up=true,down=true;for(size_t i=1;i<a.size();i++){int d=a[i]-a[i-1];up&=d>=1&&d<=3;down&=d>=-3&&d<=-1;}return up||down;};string l;int ans=0;while(getline(in,l)){istringstream ss(l);vector<int>a;int x;while(ss>>x)a.push_back(x);if(a.empty())continue;bool ok=safe(a);if(PART==2&&!ok)for(size_t i=0;i<a.size();i++){auto b=a;b.erase(b.begin()+i);if(safe(b)){ok=true;break;}}ans+=ok;}cout<<ans<<'\n';
}
