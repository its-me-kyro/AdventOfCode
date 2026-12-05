// 2020 Day 7 Part 1: Handy Haversacks
// Original story: https://adventofcode.com/2020/day/7
// Problem: Count bag colors eventually containing shiny gold.
// Approach: Reverse edges and BFS from target.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
map<string,vector<pair<int,string>>>r;string l;regex re("([0-9]+) (.+?) bags?");while(getline(in,l)){auto i=l.find(" bags contain ");string p=l.substr(0,i),c=l.substr(i+14);r[p];for(sregex_iterator it(c.begin(),c.end(),re),e;it!=e;++it)r[p].push_back({stoi((*it)[1]),(*it)[2]});}map<string,long long>memo;function<long long(string)>f=[&](string c)->long long{if(memo.count(c))return memo[c];long long n=0;for(auto [k,v]:r[c]){if(PART==1){if(v=="shiny gold"||f(v)){n=1;break;}}else n+=k*(1+f(v));}return memo[c]=n;};long long ans=0;if(PART==1)for(auto [k,v]:r)ans+=f(k);else ans=f("shiny gold");cout<<ans<<'\n';
}
