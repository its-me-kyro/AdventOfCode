// 2020 Day 14 Part 2: Docking Data
// Original story: https://adventofcode.com/2020/day/14
// Problem: Apply floating mask to addresses.
// Approach: Expand floating bits into addresses; overwrite values and sum final memory.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string l,mask;unordered_map<unsigned long long,unsigned long long>m;while(getline(in,l)){if(l.back()=='\r')l.pop_back();if(l.rfind("mask",0)==0){mask=l.substr(7);continue;}auto a=stoull(l.substr(4)),v=stoull(l.substr(l.find(" = ")+3));vector<unsigned long long>bits;for(size_t i=0;i<mask.size();i++){auto bit=1ULL<<(mask.size()-1-i);if(PART==1){if(mask[i]=='0')v&=~bit;else if(mask[i]=='1')v|=bit;}else{if(mask[i]=='1')a|=bit;else if(mask[i]=='X'){a&=~bit;bits.push_back(bit);}}}if(PART==1)m[a]=v;else{function<void(size_t,unsigned long long)>f=[&](size_t i,unsigned long long x){if(i==bits.size()){m[x]=v;return;}f(i+1,x);f(i+1,x|bits[i]);};f(0,a);}}unsigned long long ans=0;for(auto [k,v]:m)ans+=v;cout<<ans<<'\n';
}
