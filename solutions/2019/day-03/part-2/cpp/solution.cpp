// 2019 Day 3 Part 2: Crossed Wires
// Original story: https://adventofcode.com/2019/day/3
// Problem: Find intersection with smallest combined steps.
// Approach: Store first visit step for each wire and minimize summed steps.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
auto trace=[](string l){map<pair<int,int>,int>m;istringstream ss(l);string t;int x=0,y=0,s=0;while(getline(ss,t,',')){int dx=(t[0]=='R')-(t[0]=='L'),dy=(t[0]=='U')-(t[0]=='D');for(int i=stoi(t.substr(1));i>0;i--){x+=dx;y+=dy;s++;m.emplace(make_pair(x,y),s);}}return m;};string l,r;getline(in,l);getline(in,r);auto a=trace(l),b=trace(r);int best=INT_MAX;for(auto [k,s]:a)if(k!=make_pair(0,0)&&b.count(k))best=min(best,PART==1?abs(k.first)+abs(k.second):s+b[k]);cout<<best<<'\n';
}
