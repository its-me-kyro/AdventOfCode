// 2020 Day 12 Part 1: Rain Risk
// Original story: https://adventofcode.com/2020/day/12
// Problem: Find ship Manhattan distance with direct movement.
// Approach: Track heading and position, rotate by quarter turns.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long x=0,y=0,u=PART==1?1:10,v=PART==1?0:1,n;char c;while(in>>c>>n){if(c=='F'){x+=n*u;y+=n*v;}else if(c=='L'||c=='R'){for(int i=0;i<n/90;i++){long long a=u;u=c=='L'?-v:v;v=c=='L'?a:-a;}}else{int dx=(c=='E')-(c=='W'),dy=(c=='N')-(c=='S');if(PART==1){x+=dx*n;y+=dy*n;}else{u+=dx*n;v+=dy*n;}}}cout<<llabs(x)+llabs(y)<<'\n';
}
