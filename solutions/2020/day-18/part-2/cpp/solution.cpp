// 2020 Day 18 Part 2: Operation Order
// Original story: https://adventofcode.com/2020/day/18
// Problem: Addition has precedence over multiplication.
// Approach: Parse additions before products or use precedence-aware shunting yard.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string l;long long ans=0;while(getline(in,l)){l.erase(remove_if(l.begin(),l.end(),[](char c){return isspace(c);}),l.end());if(l.empty())continue;size_t i=0;auto prec=[](char c){return c=='+'?(PART==2?2:1):c=='*'?1:0;};function<long long(int)>expr;function<long long()>atom=[&](){if(l[i]=='('){i++;auto v=expr(0);i++;return v;}long long v=0;while(i<l.size()&&isdigit(l[i]))v=v*10+l[i++]-'0';return v;};expr=[&](int p){long long v=atom();while(i<l.size()&&prec(l[i])>p){char op=l[i++];long long r=expr(prec(op));v=op=='+'?v+r:v*r;}return v;};ans+=expr(0);}cout<<ans<<'\n';
}
