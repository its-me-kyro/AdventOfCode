// 2018 Day 1 Part 2: Chronal Calibration
// Original story: https://adventofcode.com/2018/day/1
// Problem: Find first repeated cumulative frequency.
// Approach: Cycle changes from zero and maintain a seen set.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<long long>a;long long n;while(in>>n)a.push_back(n);if(PART==1){cout<<accumulate(a.begin(),a.end(),0LL)<<'\n';return 0;}set<long long>s{0};long long x=0;for(size_t i=0;!a.empty();i=(i+1)%a.size()){x+=a[i];if(!s.insert(x).second){cout<<x<<'\n';return 0;}}return 1;
}
