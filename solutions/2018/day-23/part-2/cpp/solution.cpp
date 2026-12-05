// 2018 Day 23 Part 2: Experimental Emergency Teleportation
// Original story: https://adventofcode.com/2018/day/23
// Problem: Find point in most ranges nearest origin.
// Approach: Branch-and-bound cubes prioritized by possible bot count, minimum origin distance and size.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
using N=long long;using P=array<N,3>;
N dist(P p,P c,N s){N d=0;for(int i=0;i<3;i++)d+=max({c[i]-p[i],p[i]-c[i]-s+1,0LL});return d;}
int main(){
 ifstream in("input.txt");string line;vector<pair<P,N>> bots;
 const regex num("-?[0-9]+");
 while(getline(in,line)){if(line.empty())continue;vector<N> n;for(sregex_iterator i(line.begin(),line.end(),num),e;i!=e;++i)n.push_back(stoll(i->str()));if(n.size()!=4)throw runtime_error("bad bot");bots.push_back({{n[0],n[1],n[2]},n[3]});}
 if(bots.empty())throw runtime_error("missing bots");
 if(PART==1){const auto[p,r]=*max_element(bots.begin(),bots.end(),[](auto a,auto b){return a.second<b.second;});
  cout<<count_if(bots.begin(),bots.end(),[&](auto b){return dist(b.first,p,1)<=r;})<<'\n';return 0;}
 P lo=bots[0].first,hi=lo;
 for(auto [p,r]:bots)for(int i=0;i<3;i++){lo[i]=min(lo[i],p[i]-r);hi[i]=max(hi[i],p[i]+r);}
 N size=1;while(size<max({hi[0]-lo[0]+1,hi[1]-lo[1]+1,hi[2]-lo[2]+1}))size*=2;
 using Q=tuple<N,N,N,P>;priority_queue<Q,vector<Q>,greater<Q>> q;
 auto push=[&](P p,N s){N c=count_if(bots.begin(),bots.end(),[&](auto b){return dist(b.first,p,s)<=b.second;});if(c)q.emplace(-c,dist({0,0,0},p,s),s,p);};
 push(lo,size);
 while(!q.empty()){auto [count,d,s,p]=q.top();q.pop();if(s==1){cout<<d<<'\n';break;}
  for(N x:{0LL,s/2})for(N y:{0LL,s/2})for(N z:{0LL,s/2})push({p[0]+x,p[1]+y,p[2]+z},s/2);
 }
}
