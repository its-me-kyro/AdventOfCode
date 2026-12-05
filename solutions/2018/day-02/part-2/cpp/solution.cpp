// 2018 Day 2 Part 2: Inventory Management System
// Original story: https://adventofcode.com/2018/day/2
// Problem: Find common letters of IDs differing at one position.
// Approach: Index strings with one position removed, or compare Hamming distance one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string>a;string s;while(in>>s)a.push_back(s);if(PART==1){int two=0,three=0;for(auto x:a){map<char,int>m;for(char c:x)m[c]++;bool p=false,q=false;for(auto [k,v]:m){p|=v==2;q|=v==3;}two+=p;three+=q;}cout<<two*three<<'\n';}else for(size_t i=0;i<a.size();i++)for(size_t j=i+1;j<a.size();j++){if(a[i].size()!=a[j].size())continue;string c;for(size_t k=0;k<a[i].size();k++)if(a[i][k]==a[j][k])c+=a[i][k];if(c.size()+1==a[i].size()){cout<<c<<'\n';return 0;}}
}
