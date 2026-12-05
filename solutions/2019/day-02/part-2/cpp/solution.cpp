// 2019 Day 2 Part 2: 1202 Program Alarm
// Original story: https://adventofcode.com/2019/day/2
// Problem: Find noun/verb producing target output.
// Approach: Enumerate 0–99 pairs on fresh memory, return 100*noun+verb.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;getline(in,s);istringstream ss(s);vector<long long>a;string t;while(getline(ss,t,','))a.push_back(stoll(t));auto run=[&](int n,int v)->optional<long long>{auto m=a;if(m.size()<3)return nullopt;m[1]=n;m[2]=v;for(size_t i=0;i<m.size();i+=4){int op=m[i];if(op==99)return m[0];if((op!=1&&op!=2)||i+3>=m.size())return nullopt;for(int k=1;k<=3;k++)if(m[i+k]<0||m[i+k]>=(long long)m.size())return nullopt;auto x=m[m[i+1]],y=m[m[i+2]];m[m[i+3]]=op==1?x+y:x*y;}return nullopt;};if(PART==1){auto r=run(12,2);if(!r)return 1;cout<<*r<<'\n';}else{for(int n=0;n<100;n++)for(int v=0;v<100;v++){auto r=run(n,v);if(r&&*r==19690720){cout<<100*n+v<<'\n';return 0;}}return 1;}
}
