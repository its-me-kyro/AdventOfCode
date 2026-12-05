// 2022 Day 3 Part 2: Rucksack Reorganization
// Original story: https://adventofcode.com/2022/day/3
// Problem: Find shared badge per group of three.
// Approach: Intersect all three sets and sum priorities.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string>a;string s;while(in>>s)a.push_back(s);auto score=[](char c){return c>='a'?c-'a'+1:c-'A'+27;};int ans=0;if(PART==1){for(auto r:a)for(char c:r.substr(0,r.size()/2))if(r.find(c,r.size()/2)!=string::npos){ans+=score(c);break;}}else for(size_t i=0;i<a.size();i+=3)for(char c:a[i])if(a[i+1].find(c)!=string::npos&&a[i+2].find(c)!=string::npos){ans+=score(c);break;}cout<<ans<<'\n';
}
