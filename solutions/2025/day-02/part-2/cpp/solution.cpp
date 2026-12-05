// 2025 Day 2 Part 2: Gift Shop
// Original story: https://adventofcode.com/2025/day/2
// Problem: Include any repeated shorter digit sequence at least twice.
// Approach: Generate repetitions of all feasible base lengths, exclude leading zero and deduplicate invalid IDs before summing.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
using I=__int128_t;auto pow10=[](int n){I x=1;while(n--)x*=10;return x;};string s;getline(in,s);istringstream ss(s);string range;I ans=0;while(getline(ss,range,',')){auto p=range.find('-');long long lo=stoll(range.substr(0,p)),hi=stoll(range.substr(p+1));set<long long>bad;for(int len=2;len<=(int)to_string(hi).size();len++)for(int k=1;2*k<=len;k++){if(len%k||(PART==1&&len!=2*k))continue;I f=0;for(int i=0;i<len/k;i++)f+=pow10(k*i);I a=max(pow10(k-1),(lo+f-1)/f),b=min(pow10(k)-1,hi/f);for(I i=a;i<=b;i++)bad.insert((long long)(i*f));}for(auto n:bad)ans+=n;}string out;do{out+=char('0'+ans%10);ans/=10;}while(ans);reverse(out.begin(),out.end());cout<<out<<'\n';
}
