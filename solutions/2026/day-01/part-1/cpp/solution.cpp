// 2026 Day 1 Part 1: Dusty Shed
// Original story: https://adventofcode.com/2026/day/1
// Problem: Find product of the three most frequent container IDs.
// Approach: Build frequency map, sort IDs by descending frequency and multiply first three IDs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
map<long long,int> c;vector<long long>a;long long n;while(in>>n){if(!c.count(n))a.push_back(n);c[n]++;}stable_sort(a.begin(),a.end(),[&](auto x,auto y){return PART==1?c[x]>c[y]:c[x]<c[y];});long long ans=1;for(int i=0;i<3&&i<(int)a.size();i++)ans*=a[i];cout<<ans<<'\n';
}
