// 2023 Day 1 Part 2: Trebuchet?!
// Original story: https://adventofcode.com/2023/day/1
// Problem: Include spelled-out digits and overlapping matches.
// Approach: Scan every character position for digit or word starts, then take endpoints.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string> words={"zero","one","two","three","four","five","six","seven","eight","nine"};string s;long long ans=0;while(in>>s){vector<int>a;for(size_t i=0;i<s.size();i++){if(isdigit(s[i]))a.push_back(s[i]-'0');else if(PART==2)for(int n=1;n<=9;n++)if(s.compare(i,words[n].size(),words[n])==0)a.push_back(n);}if(!a.empty())ans+=10*a.front()+a.back();}cout<<ans<<'\n';
}
