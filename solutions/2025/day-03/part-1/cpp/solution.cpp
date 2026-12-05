// 2025 Day 3 Part 1: Lobby
// Original story: https://adventofcode.com/2025/day/3
// Problem: Find maximum two-digit joltage from each battery bank in order.
// Approach: Choose largest possible first digit with at least one following digit; choose max suffix digit.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long ans=0;string s;int k=PART==1?2:12;while(in>>s){if((int)s.size()<k)return 1;int start=0;long long v=0;for(int left=k;left>0;left--){int i=start;for(int j=start+1;j<=(int)s.size()-left;j++)if(s[j]>s[i])i=j;v=v*10+s[i]-'0';start=i+1;}ans+=v;}cout<<ans<<'\n';
}
