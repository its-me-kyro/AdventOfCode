// 2020 Day 22 Part 2: Crab Combat
// Original story: https://adventofcode.com/2020/day/22
// Problem: Play recursive combat.
// Approach: Track per-game repeated states, recurse on eligible subdecks, score winner.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
deque<int>a,b;string l;int section=0;while(getline(in,l)){if(!l.empty()&&l.back()=='\r')l.pop_back();if(l.empty())continue;if(l.rfind("Player",0)==0){section++;continue;}(section==1?a:b).push_back(stoi(l));}using R=pair<int,deque<int>>;function<R(deque<int>,deque<int>)>play=[&](deque<int>a,deque<int>b)->R{set<pair<deque<int>,deque<int>>>seen;while(!a.empty()&&!b.empty()){if(PART==2&&!seen.insert({a,b}).second)return {1,a};int x=a.front(),y=b.front();a.pop_front();b.pop_front();int w=PART==2&&(int)a.size()>=x&&(int)b.size()>=y?play(deque<int>(a.begin(),a.begin()+x),deque<int>(b.begin(),b.begin()+y)).first:x>y?1:2;if(w==1){a.push_back(x);a.push_back(y);}else{b.push_back(y);b.push_back(x);}}return a.empty()?R{2,b}:R{1,a};};auto d=play(a,b).second;long long ans=0;for(size_t i=0;i<d.size();i++)ans+=1LL*d[i]*(d.size()-i);cout<<ans<<'\n';
}
