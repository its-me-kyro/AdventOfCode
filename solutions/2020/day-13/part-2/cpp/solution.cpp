// 2020 Day 13 Part 2: Shuttle Search
// Original story: https://adventofcode.com/2020/day/13
// Problem: Find timestamp meeting offset congruences.
// Approach: Incrementally combine t=-offset mod bus using CRT and LCM.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long t;string s;in>>t>>s;istringstream ss(s);string b;vector<pair<long long,long long>>a;long long i=0;while(getline(ss,b,',')){if(b!="x")a.push_back({i,stoll(b)});i++;}if(PART==1){long long best=LLONG_MAX,ans=0;for(auto [i,n]:a){long long w=(n-t%n)%n;if(w<best){best=w;ans=w*n;}}cout<<ans<<'\n';}else{long long x=0,step=1;for(auto [i,n]:a){long long g=gcd(step,n);if((x+i)%g)return 1;while((x+i)%n)x+=step;step=step/g*n;}cout<<x<<'\n';}
}
