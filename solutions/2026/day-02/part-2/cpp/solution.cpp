// 2026 Day 2 Part 2: Fulminating Farmland
// Original story: https://adventofcode.com/2026/day/2
// Problem: Reorder instructions to maximize travel distance.
// Approach: Group identical colors, then visit occupied colors in decreasing cyclic order from red; each repeat contributes six, transitions choose furthest available next color.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;in>>s;string colors="roygbv";auto dist=[](int a,int b){int d=(b-a+6)%6;return d?d:6;};int pos=0;long long ans=0;set<int> seen;for(char c:s){int x=colors.find(c);if(x<0||x>=6)return 1;ans+=dist(pos,x);pos=x;seen.insert(x);}if(PART==2){vector<int>a(seen.begin(),seen.end());ans=0;do{long long v=6LL*(s.size()-a.size());pos=0;for(int x:a){v+=dist(pos,x);pos=x;}ans=max(ans,v);}while(next_permutation(a.begin(),a.end()));}cout<<ans<<'\n';
}
