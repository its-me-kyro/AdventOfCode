// 2023 Day 2 Part 1: Cube Conundrum
// Original story: https://adventofcode.com/2023/day/2
// Problem: Sum IDs of games possible with given cube limits.
// Approach: Parse draws, compare maximum of each color to limits.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string l;long long ans=0;regex r("([0-9]+) (red|green|blue)");while(getline(in,l)){auto p=l.find(':');if(p==string::npos)continue;int id=stoi(l.substr(5,p-5));map<string,int>m;for(sregex_iterator i(l.begin(),l.end(),r),e;i!=e;++i){string c=(*i)[2];m[c]=max(m[c],stoi((*i)[1]));}ans+=PART==1?(m["red"]<=12&&m["green"]<=13&&m["blue"]<=14?id:0):1LL*m["red"]*m["green"]*m["blue"];}cout<<ans<<'\n';
}
