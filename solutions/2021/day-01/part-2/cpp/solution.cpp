// 2021 Day 1 Part 2: Sonar Sweep
// Original story: https://adventofcode.com/2021/day/1
// Problem: Count increases of three-value sliding sums.
// Approach: Compare value i with i-3, since other terms cancel.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<long long>a;long long n;while(in>>n)a.push_back(n);int k=PART==1?1:3,ans=0;for(size_t i=k;i<a.size();i++)ans+=a[i]>a[i-k];cout<<ans<<'\n';
}
