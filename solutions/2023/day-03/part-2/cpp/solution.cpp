// 2023 Day 3 Part 2: Gear Ratios
// Original story: https://adventofcode.com/2023/day/3
// Problem: Sum gear ratios for stars adjacent to exactly two numbers.
// Approach: Map each star to distinct adjacent number IDs and multiply when count two.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string>a;string l;while(in>>l)a.push_back(l);map<pair<int,int>,vector<long long>>m;long long ans=0;for(int y=0;y<(int)a.size();y++)for(int x=0;x<(int)a[y].size();){if(!isdigit(a[y][x])){x++;continue;}int b=x;while(x<(int)a[y].size()&&isdigit(a[y][x]))x++;long long n=stoll(a[y].substr(b,x-b));bool sym=false;for(int j=max(0,y-1);j<min((int)a.size(),y+2);j++)for(int i=max(0,b-1);i<min((int)a[j].size(),x+1);i++){char c=a[j][i];sym|=!isdigit(c)&&c!='.';if(c=='*')m[{i,j}].push_back(n);}if(sym)ans+=n;}if(PART==2){ans=0;for(auto [k,v]:m)if(v.size()==2)ans+=v[0]*v[1];}cout<<ans<<'\n';
}
