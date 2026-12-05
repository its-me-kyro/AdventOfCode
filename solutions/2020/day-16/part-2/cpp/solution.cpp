// 2020 Day 16 Part 2: Ticket Translation
// Original story: https://adventofcode.com/2020/day/16
// Problem: Find product of departure fields on own ticket.
// Approach: Filter valid tickets; intersect column candidates and solve bipartite assignment.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
struct Field{string name;vector<pair<int,int>> ranges;};vector<Field>f;vector<int>mine;vector<vector<int>>tickets;string l;int section=0;regex re("([0-9]+)-([0-9]+)");auto parse=[](string s){vector<int>t;istringstream ss(s);string x;while(getline(ss,x,','))t.push_back(stoi(x));return t;};while(getline(in,l)){if(!l.empty()&&l.back()=='\r')l.pop_back();if(l.empty())continue;if(l=="your ticket:"){section=1;continue;}if(l=="nearby tickets:"){section=2;continue;}if(!section){Field x{l.substr(0,l.find(':')),{}};for(sregex_iterator i(l.begin(),l.end(),re),e;i!=e;++i)x.ranges.push_back({stoi((*i)[1]),stoi((*i)[2])});f.push_back(x);}else if(section==1)mine=parse(l);else tickets.push_back(parse(l));}auto valid=[](int v,const Field&f){for(auto [a,b]:f.ranges)if(a<=v&&v<=b)return true;return false;};auto ok=[&](int v){for(auto &x:f)if(valid(v,x))return true;return false;};long long ans=0;vector<vector<int>>good{mine};for(auto t:tickets){bool yes=true;for(int v:t)if(!ok(v)){ans+=v;yes=false;}if(yes)good.push_back(t);}if(PART==1){cout<<ans<<'\n';return 0;}int n=f.size();vector<vector<int>>opts(n);vector<int>ord(n),assigned(n);vector<bool>used(n);iota(ord.begin(),ord.end(),0);for(int i=0;i<n;i++)for(int j=0;j<n;j++){bool yes=true;for(auto &t:good)yes&=valid(t[j],f[i]);if(yes)opts[i].push_back(j);}sort(ord.begin(),ord.end(),[&](int a,int b){return opts[a].size()<opts[b].size();});function<bool(int)>match=[&](int k){if(k==n)return true;int i=ord[k];for(int j:opts[i])if(!used[j]){used[j]=true;assigned[i]=j;if(match(k+1))return true;used[j]=false;}return false;};if(!match(0))return 1;ans=1;for(int i=0;i<n;i++)if(f[i].name.rfind("departure",0)==0)ans*=mine[assigned[i]];cout<<ans<<'\n';
}
