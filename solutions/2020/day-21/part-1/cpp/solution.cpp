// 2020 Day 21 Part 1: Allergen Assessment
// Original story: https://adventofcode.com/2020/day/21
// Problem: Count safe ingredient occurrences.
// Approach: Intersect ingredient sets across foods naming each allergen; exclude union of candidates.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
map<string,int>counts;map<string,set<string>>cand;string l;while(getline(in,l)){if(!l.empty()&&l.back()=='\r')l.pop_back();auto pos=l.find(" (contains ");istringstream s(l.substr(0,pos));set<string>food;string v;while(s>>v){food.insert(v);counts[v]++;}string a=l.substr(pos+11);a.pop_back();istringstream t(a);while(getline(t,v,',')){v.erase(remove(v.begin(),v.end(),' '),v.end());if(!cand.count(v))cand[v]=food;else{set<string>b;set_intersection(food.begin(),food.end(),cand[v].begin(),cand[v].end(),inserter(b,b.end()));cand[v]=move(b);}}}if(PART==1){set<string>d;for(auto &[k,s]:cand)d.insert(s.begin(),s.end());int ans=0;for(auto [k,n]:counts)if(!d.count(k))ans+=n;cout<<ans<<'\n';}else{vector<string>keys,out;for(auto &[k,s]:cand)keys.push_back(k);set<string>used;function<bool(size_t)>match=[&](size_t k){if(k==keys.size())return true;for(auto i:cand[keys[k]])if(!used.count(i)){used.insert(i);out.push_back(i);if(match(k+1))return true;out.pop_back();used.erase(i);}return false;};if(!match(0))return 1;for(size_t i=0;i<out.size();i++)cout<<(i?",":"")<<out[i];cout<<'\n';}
}
