// 2020 Day 6 Part 1: Custom Customs
// Original story: https://adventofcode.com/2020/day/6
// Problem: Sum group counts of any yes answer.
// Approach: Union character sets within each group.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
int uni=0,inter=(1<<26)-1,ans=0,n=0;auto flush=[&](){if(n)ans+=__builtin_popcount((unsigned)(PART==1?uni:inter));uni=0;inter=(1<<26)-1;n=0;};string l;while(getline(in,l)){if(l.find_first_not_of(" \t\r")==string::npos){flush();continue;}int v=0;for(char c:l)if(c>='a'&&c<='z')v|=1<<(c-'a');uni|=v;inter&=v;n++;}flush();cout<<ans<<'\n';
}
