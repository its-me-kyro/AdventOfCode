// 2018 Day 22 Part 2: Mode Maze
// Original story: https://adventofcode.com/2018/day/22
// Problem: Find shortest rescue time using equipment restrictions.
// Approach: Dijkstra/A* on coordinate and tool, switch cost seven and movement cost one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main(){
 ifstream in("input.txt");string token,xy;long long depth;
 in>>token>>depth>>token>>xy;replace(xy.begin(),xy.end(),',',' ');istringstream pos(xy);int tx,ty;pos>>tx>>ty;
 vector<vector<int>> g;
 auto region=[&](int x,int y){
  int h=g.size(),w=h?g[0].size():0;
  if(y>=h||x>=w){
   int nw=x<w?w:max({1,2*w,x+1}),nh=y<h?h:max({1,2*h,y+1});
   g.resize(nh);for(auto&row:g)row.resize(nw);
   for(int yy=0;yy<nh;yy++)for(int xx=yy<h?w:0;xx<nw;xx++){
    long long v=(!xx&&!yy)||(xx==tx&&yy==ty)?0:!yy?16807LL*xx:!xx?48271LL*yy:1LL*g[yy][xx-1]*g[yy-1][xx];
    g[yy][xx]=(v+depth)%20183;
   }
  }
  return g[y][x]%3;
 };
 if(PART==1){region(tx,ty);long long risk=0;for(int y=0;y<=ty;y++)for(int x=0;x<=tx;x++)risk+=g[y][x]%3;cout<<risk<<'\n';return 0;}
 constexpr int torch=1;
 if(region(0,0)==torch||region(tx,ty)==torch)throw runtime_error("torch forbidden at start or goal");
 using S=array<int,3>;using Q=pair<int,pair<int,S>>;map<S,int> dist;
 priority_queue<Q,vector<Q>,greater<Q>> heap;
 auto relax=[&](S s,int c){auto [it,ins]=dist.emplace(s,c);
  if(ins||c<it->second){it->second=c;heap.push({c+abs(tx-s[0])+abs(ty-s[1])+7*(s[2]!=torch),{c,s}});}
 };
 relax({0,0,torch},0);
 while(!heap.empty()){
  auto [c,s]=heap.top().second;heap.pop();if(dist[s]!=c)continue;
  auto [x,y,t]=s;if(x==tx&&y==ty&&t==torch){cout<<c<<'\n';break;}
  relax({x,y,3-region(x,y)-t},c+7);
  for(auto [dx,dy]:array<pair<int,int>,4>{{{1,0},{-1,0},{0,1},{0,-1}}}){
   const int xx=x+dx,yy=y+dy;if(xx>=0&&yy>=0&&region(xx,yy)!=t)relax({xx,yy,t},c+1);
  }
 }
}
