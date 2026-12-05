// 2020 Day 5 Part 1: Binary Boarding
// Original story: https://adventofcode.com/2020/day/5
// Problem: Find maximum seat ID.
// Approach: Translate F/L to zero and B/R to one, parse binary.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<int>a;string s;while(in>>s){int n=0;for(char c:s)n=n*2+(c=='B'||c=='R');a.push_back(n);}sort(a.begin(),a.end());if(PART==1)cout<<a.back()<<'\n';else for(size_t i=1;i<a.size();i++)if(a[i]-a[i-1]==2){cout<<a[i]-1<<'\n';return 0;}
}
