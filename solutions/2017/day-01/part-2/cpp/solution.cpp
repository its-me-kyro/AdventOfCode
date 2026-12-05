// 2017 Day 1 Part 2: Inverse Captcha
// Original story: https://adventofcode.com/2017/day/1
// Problem: Match halfway-around digit instead.
// Approach: Use offset n/2 in the same circular comparison.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;in>>s;int n=s.size(),ans=0;for(int i=0;i<n;i++)if(s[i]==s[(i+(PART==1?1:n/2))%n])ans+=s[i]-'0';cout<<ans<<'\n';
}
