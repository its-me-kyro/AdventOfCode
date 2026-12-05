// 2020 Day 19 Part 1: Monster Messages
// Original story: https://adventofcode.com/2020/day/19
// Problem: Count messages matching grammar rule zero.
// Approach: Memoized parser returning reachable end offsets for rule and start.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
map<int,char>terminal;map<int,vector<vector<int>>>rules;string l;while(getline(in,l)){if(!l.empty()&&l.back()=='\r')l.pop_back();if(l.empty())break;auto p=l.find(':');int n=stoi(l.substr(0,p));string r=l.substr(p+2);if(r[0]=='"'){terminal[n]=r[1];continue;}istringstream ss(r);string a;while(getline(ss,a,'|')){istringstream t(a);int v;vector<int>b;while(t>>v)b.push_back(v);rules[n].push_back(b);}}if(PART==2&&rules.count(8)&&rules.count(11)){rules[8]={{42},{42,8}};rules[11]={{42,31},{42,11,31}};}int ans=0;while(in>>l){map<pair<int,int>,set<int>>memo;function<set<int>(int,int)>ends=[&](int r,int i)->set<int>{if(i>=(int)l.size())return {};auto k=make_pair(r,i);if(memo.count(k))return memo[k];set<int>out;if(terminal.count(r)){if(l[i]==terminal[r])out.insert(i+1);}else for(auto &seq:rules[r]){set<int>ps{i};for(int n:seq){set<int>next;for(int p:ps){auto q=ends(n,p);next.insert(q.begin(),q.end());}ps=move(next);}out.insert(ps.begin(),ps.end());}return memo[k]=out;};ans+=ends(0,0).count(l.size());}cout<<ans<<'\n';
}
