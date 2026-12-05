// 2021 Day 2 Part 2: Dive!
// Original story: https://adventofcode.com/2021/day/2
// Problem: Track aim and change depth when moving forward.
// Approach: Update aim on down/up and depth += aim*forward distance.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long x=0,y=0,aim=0,n;string s;while(in>>s>>n){if(s=="forward"){x+=n;if(PART==2)y+=aim*n;}else{long long d=s=="down"?n:-n;if(PART==1)y+=d;else aim+=d;}}cout<<x*y<<'\n';
}
