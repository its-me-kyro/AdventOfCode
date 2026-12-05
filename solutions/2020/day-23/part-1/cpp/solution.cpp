// 2020 Day 23 Part 1: Crab Cups
// Original story: https://adventofcode.com/2020/day/23
// Problem: Find labels clockwise after cup one after 100 moves.
// Approach: Maintain circular successor array and splice three removed cups after destination.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;in>>s;vector<int>a;for(char c:s)a.push_back(c-'0');int size=PART==1?a.size():1000000,moves=PART==1?100:10000000;vector<int>next(size+1);int prev=a[0];for(size_t i=1;i<a.size();i++){next[prev]=a[i];prev=a[i];}for(int x=*max_element(a.begin(),a.end())+1;x<=size;x++){next[prev]=x;prev=x;}next[prev]=a[0];int cur=a[0];for(int t=0;t<moves;t++){int x=next[cur],y=next[x],z=next[y];next[cur]=next[z];int d=cur==1?size:cur-1;while(d==x||d==y||d==z)d=d==1?size:d-1;next[z]=next[d];next[d]=x;cur=next[cur];}if(PART==1){for(int i=next[1];i!=1;i=next[i])cout<<i;cout<<'\n';}else cout<<1LL*next[1]*next[next[1]]<<'\n';
}
