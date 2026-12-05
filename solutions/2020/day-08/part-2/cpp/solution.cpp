// 2020 Day 8 Part 2: Handheld Halting
// Original story: https://adventofcode.com/2020/day/8
// Problem: Repair one jmp/nop to terminate.
// Approach: Try each swap or use reverse reachability to exit; simulate repaired program.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<pair<string,int>>a;string s;int n;while(in>>s>>n)a.push_back({s,n});auto run=[&](int swap){int i=0,acc=0;set<int>seen;while(i>=0&&i<(int)a.size()&&seen.insert(i).second){auto [op,v]=a[i];if(i==swap)op=op=="jmp"?"nop":"jmp";if(op=="acc")acc+=v;i+=op=="jmp"?v:1;}return make_pair(i==(int)a.size(),acc);};if(PART==1)cout<<run(-1).second<<'\n';else for(int i=0;i<(int)a.size();i++)if(a[i].first!="acc"){auto [ok,v]=run(i);if(ok){cout<<v<<'\n';return 0;}}
}
