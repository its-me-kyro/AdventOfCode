// 2017 Day 3 Part 2: Spiral Memory
// Original story: https://adventofcode.com/2017/day/3
// Problem: Find first neighbor-sum spiral value above input.
// Approach: Generate spiral coordinates and sum eight already-filled neighbors.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long n;in>>n;if(PART==1){long long r=0;while((2*r+1)*(2*r+1)<n)r++;long long best=LLONG_MAX;for(int i=0;i<4;i++)best=min(best,llabs(n-((2*r+1)*(2*r+1)-r-2*r*i)));cout<<r+best<<'\n';return 0;}map<pair<int,int>,long long> a{{{0,0},1}};int x=0,y=0,d=0,dx[]={1,0,-1,0},dy[]={0,1,0,-1};for(int len=1;;len++)for(int rep=0;rep<2;rep++,d++)for(int k=0;k<len;k++){x+=dx[d%4];y+=dy[d%4];long long v=0;for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)v+=a[{x+i,y+j}];if(v>n){cout<<v<<'\n';return 0;}a[{x,y}]=v;}
}
