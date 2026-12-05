// 2020 Day 10 Part 1: Adapter Array
// Original story: https://adventofcode.com/2020/day/10
// Problem: Multiply counts of 1- and 3-jolt differences.
// Approach: Sort with outlet zero and device max+3.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<int>a{0};int n;while(in>>n)a.push_back(n);sort(a.begin(),a.end());a.push_back(a.back()+3);if(PART==1){int one=0,three=0;for(size_t i=1;i<a.size();i++){one+=a[i]-a[i-1]==1;three+=a[i]-a[i-1]==3;}cout<<one*three<<'\n';}else{map<int,unsigned long long>m{{0,1}};for(size_t i=1;i<a.size();i++)m[a[i]]=m[a[i]-1]+m[a[i]-2]+m[a[i]-3];cout<<m[a.back()]<<'\n';}
}
