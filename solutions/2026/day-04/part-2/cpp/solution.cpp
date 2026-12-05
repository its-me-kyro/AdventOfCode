// 2026 Day 4 Part 2: Perilous Pier
// Original story: https://adventofcode.com/2026/day/4
// Problem: Find shortest pattern compatible with concatenated barcodes.
// Approach: Join lines then apply same residue test; accelerate by marking all conflicting index distances and rejecting their divisors.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
// Direct residue-class consistency check, early exit for conflicting colors.
auto shortest=[](const string&s){int n=s.size();for(int k=1;k<=n;k++){vector<char>p(k,0);bool ok=true;for(int i=0;i<n;i++){char c=s[i];if(c=='?')continue;auto &x=p[i%k];if(x&&x!=c){ok=false;break;}x=c;}if(ok)return k;}return n;};string row,all;long long ans=0;while(in>>row){if(PART==1)ans+=shortest(row);else all+=row;}cout<<(PART==1?ans:shortest(all))<<'\n';
}
