// 2021 Day 3 Part 2: Binary Diagnostic
// Original story: https://adventofcode.com/2021/day/3
// Problem: Find oxygen and CO2 ratings.
// Approach: Filter candidates column by column with prescribed majority/minority tie rules.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string>a;string s;while(in>>s)a.push_back(s);int n=a[0].size();if(PART==1){long long g=0;for(int i=0;i<n;i++){int one=0;for(auto &r:a)one+=r[i]=='1';g=g*2+(one*2>=(int)a.size());}cout<<g*((1LL<<n)-1-g)<<'\n';}else{auto rating=[&](bool ox){auto b=a;for(int i=0;i<n&&b.size()>1;i++){int one=0;for(auto &r:b)one+=r[i]=='1';int zero=b.size()-one;char c=(!zero||(one&&(ox?one>=zero:one<zero)))?'1':'0';b.erase(remove_if(b.begin(),b.end(),[&](string r){return r[i]!=c;}),b.end());}return stoll(b[0],nullptr,2);};cout<<rating(true)*rating(false)<<'\n';}
}
