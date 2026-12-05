// 2025 Day 4 Part 2: Printing Department
// Original story: https://adventofcode.com/2025/day/4
// Problem: Repeatedly remove accessible rolls and count total removed.
// Approach: Queue eligible rolls, delete one at a time and decrement neighboring counts, enqueue newly eligible rolls.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main(){ifstream in("input.txt"); vector<string> g; string s;while(getline(in,s)){if(!s.empty()&&s.back()=='\r')s.pop_back();if(!s.empty())g.push_back(s);}long long ans=0;
while(true){vector<pair<int,int>> batch;for(int r=0;r<(int)g.size();r++)for(int c=0;c<(int)g[r].size();c++)if(g[r][c]=='@'){int n=0;for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)if((a||b)&&r+a>=0&&r+a<(int)g.size()&&c+b>=0&&c+b<(int)g[r+a].size()&&g[r+a][c+b]=='@')n++;if(n<4)batch.push_back({r,c});}ans+=batch.size();if(PART==1||batch.empty())break;for(auto [r,c]:batch)g[r][c]='.';}cout<<ans<<'\n';}
