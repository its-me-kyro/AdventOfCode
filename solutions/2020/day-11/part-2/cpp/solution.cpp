// 2020 Day 11 Part 2: Seating System
// Original story: https://adventofcode.com/2020/day/11
// Problem: Use first visible seat in each direction, threshold five.
// Approach: Precompute visible-neighbor lists and iterate until stable.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string>a;string s;while(in>>s)a.push_back(s);int h=a.size(),w=a[0].size(),limit=PART==1?4:5;while(true){auto b=a;for(int y=0;y<h;y++)for(int x=0;x<w;x++){if(a[y][x]=='.')continue;int n=0;for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){if(!dx&&!dy)continue;int i=x+dx,j=y+dy;while(i>=0&&i<w&&j>=0&&j<h){if(a[j][i]!='.'){n+=a[j][i]=='#';break;}if(PART==1)break;i+=dx;j+=dy;}}if(a[y][x]=='L'&&n==0)b[y][x]='#';else if(a[y][x]=='#'&&n>=limit)b[y][x]='L';}if(a==b)break;a=move(b);}int ans=0;for(auto r:a)ans+=count(r.begin(),r.end(),'#');cout<<ans<<'\n';
}
