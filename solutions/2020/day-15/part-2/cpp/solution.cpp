// 2020 Day 15 Part 2: Rambunctious Recitation
// Original story: https://adventofcode.com/2020/day/15
// Problem: Find 30 millionth number.
// Approach: Use dense integer array of last turns for speed, updating in O(n).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;getline(in,s);istringstream ss(s);vector<int>a;string t;while(getline(ss,t,','))a.push_back(stoi(t));const int n=PART==1?2020:30000000;if((int)a.size()>=n){cout<<a[n-1]<<'\n';return 0;}
vector<int> last(n);unordered_map<int,int> outside;auto at=[&](int x)->int&{return x<n?last[x]:outside[x];};for(int i=0;i+1<(int)a.size();i++)at(a[i])=i+1;int x=a.back();for(int i=a.size();i<n;i++){int &slot=at(x);int prev=slot;slot=i;x=prev?i-prev:0;}cout<<x<<'\n';
}
