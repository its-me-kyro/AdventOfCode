// 2016 Day 2 Part 2: Bathroom Security
// Original story: https://adventofcode.com/2016/day/2
// Problem: Decode on the diamond keypad.
// Approach: Use a coordinate map of valid diamond keys with identical movement logic.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string> k=PART==1?vector<string>{"123","456","789"}:vector<string>{"  1  "," 234 ","56789"," ABC ","  D  "};int x=PART==1?1:0,y=PART==1?1:2;string line,ans;while(in>>line){for(char c:line){int a=x+(c=='R')-(c=='L'),b=y+(c=='D')-(c=='U');if(b>=0&&b<(int)k.size()&&a>=0&&a<(int)k[b].size()&&k[b][a]!=' '){x=a;y=b;}}ans+=k[y][x];}cout<<ans<<'\n';
}
