// 2015 Day 2 Part 2: I Was Told There Would Be No Math
// Original story: https://adventofcode.com/2015/day/2
// Problem: Calculate ribbon and bow lengths.
// Approach: Sort dimensions; add twice the two smallest plus volume.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long ans=0,a,b,c;char x,y;while(in>>a>>x>>b>>y>>c){array<long long,3>d{a,b,c};sort(d.begin(),d.end());ans+=PART==1?2*(a*b+b*c+c*a)+d[0]*d[1]:2*(d[0]+d[1])+a*b*c;}cout<<ans<<'\n';
}
