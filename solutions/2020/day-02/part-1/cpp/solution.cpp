// 2020 Day 2 Part 1: Password Philosophy
// Original story: https://adventofcode.com/2020/day/2
// Problem: Count passwords satisfying character count bounds.
// Approach: Parse min-max letter and count occurrences.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
int a,b,ans=0;char dash,c,colon;string s;while(in>>a>>dash>>b>>c>>colon>>s){int n=count(s.begin(),s.end(),c);ans+=PART==1?n>=a&&n<=b:((a>0&&a<=(int)s.size()&&s[a-1]==c)!=(b>0&&b<=(int)s.size()&&s[b-1]==c));}cout<<ans<<'\n';
}
