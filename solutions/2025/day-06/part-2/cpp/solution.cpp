// 2025 Day 6 Part 2: Trash Compactor
// Original story: https://adventofcode.com/2025/day/6
// Problem: Read numbers vertically by individual character columns instead.
// Approach: Preserve original spaces; split blocks at blank columns and extract digits top-down per column, apply block operator.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main(){ifstream in("input.txt");vector<string> g;string s;size_t w=0;while(getline(in,s)){if(!s.empty()&&s.back()=='\r')s.pop_back();g.push_back(s);w=max(w,s.size());}while(!g.empty()&&g.back().empty())g.pop_back();for(auto &r:g)r.resize(w,' ');auto blank=[&](size_t c){for(auto &r:g)if(r[c]!=' ')return false;return true;};long long ans=0;for(size_t i=0;i<w;){if(blank(i)){i++;continue;}size_t j=i+1;while(j<w&&!blank(j))j++;bool mul=g.back().substr(i,j-i).find('*')!=string::npos;long long acc=mul?1:0;auto add=[&](string t){if(t.find_first_not_of(' ')==string::npos)return;long long v=stoll(t);if(mul)acc*=v;else acc+=v;};if(PART==1){for(size_t r=0;r+1<g.size();r++)add(g[r].substr(i,j-i));}else{for(size_t c=i;c<j;c++){string t;for(size_t r=0;r+1<g.size();r++)if(g[r][c]!=' ')t+=g[r][c];add(t);}}ans+=acc;i=j;}cout<<ans<<'\n';}
