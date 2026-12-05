// 2025 Day 8 Part 1: Playground
// Original story: https://adventofcode.com/2025/day/8
// Problem: Connect nearest junction-box pairs and multiply three largest circuit sizes.
// Approach: Sort all pairwise squared Euclidean distances, process first required number of pairs using union-find (including redundant pairs).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main(int argc,char**argv){int limit=1000;for(int i=1;i+1<argc;i++)if(string(argv[i])=="--pairs")limit=stoi(argv[++i]);ifstream in("input.txt");string s;vector<array<long long,3>>p;while(getline(in,s)){if(s.empty())continue;replace(s.begin(),s.end(),',',' ');istringstream ss(s);array<long long,3>a;ss>>a[0]>>a[1]>>a[2];p.push_back(a);}int n=p.size();vector<tuple<long long,int,int>>e;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){long long d=0;for(int k=0;k<3;k++){auto v=p[i][k]-p[j][k];d+=v*v;}e.emplace_back(d,i,j);}sort(e.begin(),e.end());vector<int>par(n),sz(n,1);iota(par.begin(),par.end(),0);function<int(int)> find=[&](int x){return par[x]==x?x:par[x]=find(par[x]);};int rem=n;for(int k=0;k<(int)e.size()&&(PART==2||k<limit);k++){auto [d,i,j]=e[k];int a=find(i),b=find(j);if(a==b)continue;if(sz[a]<sz[b])swap(a,b);par[b]=a;sz[a]+=sz[b];if(--rem==1&&PART==2){cout<<p[i][0]*p[j][0]<<'\n';return 0;}}if(PART==1){vector<int>v;for(int i=0;i<n;i++)if(par[i]==i)v.push_back(sz[i]);sort(v.rbegin(),v.rend());long long ans=1;for(int i=0;i<min(3,(int)v.size());i++)ans*=v[i];cout<<ans<<'\n';}}
