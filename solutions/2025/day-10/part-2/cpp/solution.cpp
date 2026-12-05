// 2025 Day 10 Part 2: Factory
// Original story: https://adventofcode.com/2025/day/10
// Problem: Find minimum presses to satisfy joltage counters.
// Approach: Solve nonnegative integer linear equations minimizing sum of button counts via branch-and-bound or ILP; verify exact solution.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
using ll=long long;const ll INF=LLONG_MAX/4;
vector<int> nums(string s){replace(s.begin(),s.end(),',',' ');istringstream in(s);vector<int>v;int x;while(in>>x)v.push_back(x);return v;}
string parity(const vector<int>&v){string s;for(int x:v)s+='0'+x%2;return s;}
int main(){ifstream in("input.txt");string s;ll ans=0;while(getline(in,s)){if(s.empty())continue;size_t l=s.find('['),r=s.find(']'),a=s.find('{'),b=s.find('}');string lights=s.substr(l+1,r-l-1);auto target=nums(s.substr(a+1,b-a-1));vector<vector<int>> buttons;for(size_t i=s.find('(');i!=string::npos;i=s.find('(',i+1)){auto j=s.find(')',i);buttons.push_back(nums(s.substr(i+1,j-i-1)));}map<string,vector<pair<vector<int>,int>>>groups;vector<int>counts(target.size());function<void(int,int)> gen=[&](int i,int cost){if(i==(int)buttons.size()){groups[parity(counts)].push_back({counts,cost});return;}gen(i+1,cost);for(int j:buttons[i])counts[j]++;gen(i+1,cost+1);for(int j:buttons[i])counts[j]--;};gen(0,0);if(PART==1){string k;for(char ch:lights)k+=ch=='#'?'1':'0';int best=INT_MAX;for(auto &[c,cost]:groups[k])best=min(best,cost);if(best==INT_MAX)throw runtime_error("No valid light states");ans+=best;continue;}map<vector<int>,ll>memo;function<ll(const vector<int>&)>solve=[&](const vector<int>&t)->ll{if(all_of(t.begin(),t.end(),[](int x){return x==0;}))return 0;if(memo.count(t))return memo[t];ll best=INF;for(auto &[c,cost]:groups[parity(t)]){vector<int>next(t.size());bool ok=true;for(size_t i=0;i<t.size();i++){if(c[i]>t[i]){ok=false;break;}next[i]=(t[i]-c[i])/2;}if(ok){ll v=solve(next);if(v<INF)best=min(best,cost+2*v);}}return memo[t]=best;};ll v=solve(target);if(v>=INF)throw runtime_error("No valid press counts");ans+=v;}cout<<ans<<'\n';}
