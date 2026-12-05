// 2020 Day 1 Part 2: Report Repair
// Original story: https://adventofcode.com/2020/day/1
// Problem: Find three entries totaling 2020.
// Approach: Fix one value and run two-sum on remaining values.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<long long>a;long long n;while(in>>n)a.push_back(n);for(size_t i=0;i<a.size();i++){unordered_set<long long>s;for(size_t j=i+1;j<a.size();j++){if(PART==1&&a[i]+a[j]==2020){cout<<a[i]*a[j]<<'\n';return 0;}if(PART==2&&s.count(2020-a[i]-a[j])){cout<<a[i]*a[j]*(2020-a[i]-a[j])<<'\n';return 0;}s.insert(a[j]);}}return 1;
}
