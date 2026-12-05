// 2020 Day 25 Part 1: Combo Breaker
// Original story: https://adventofcode.com/2020/day/25
// Problem: Derive shared encryption key.
// Approach: Find discrete logarithm of public key base seven mod 20201227, then modular exponentiate other key.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long a,b;in>>a>>b;const long long mod=20201227;long long x=1,y=1;for(long long i=0;i<mod;i++){if(x==a){cout<<y<<'\n';return 0;}x=x*7%mod;y=y*b%mod;}return 1;
}
