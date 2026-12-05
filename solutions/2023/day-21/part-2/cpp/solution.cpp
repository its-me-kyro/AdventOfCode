// 2023 Day 21 Part 2: Step Counter
// Original story: https://adventofcode.com/2023/day/21
// Problem: Count on infinite repeated tile after huge step count.
// Approach: Sample counts at target residue modulo tile period, verify stable quadratic differences before extrapolating.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
constexpr int part=2;
long long mod(long long a,int b){return (a%b+b)%b;}
int main(int argc,char** argv){
 ifstream in("input.txt"); vector<string> g;string row;
 while(getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();g.push_back(row);}
 if(g.empty()||g[0].empty())throw runtime_error("empty garden");
 int h=g.size(),w=g[0].size(),sx=-1,sy=-1;
 for(int y=0;y<h;++y){
  if(int(g[y].size())!=w)throw runtime_error("nonrectangular garden");
  for(int x=0;x<w;++x)if(g[y][x]=='S'){
   if(sx>=0)throw runtime_error("multiple starts");
   sx=x;sy=y;
  }
 }
 if(sx<0)throw runtime_error("missing start");
 if(argc!=1&&(argc!=3||string(argv[1])!="--steps"))throw runtime_error("use --steps N");
 long long target=argc==3?stoll(argv[2]):part==1?64:26501365;
 if(target<0||target>200000000)throw runtime_error("unsupported step count");
 const array<pair<int,int>,4> dirs{{{1,0},{-1,0},{0,1},{0,-1}}};
 if(part==1){
  set<pair<int,int>> front{{sx,sy}};
  for(long long k=0;k<target;++k){
   set<pair<int,int>> next;
   for(auto [x,y]:front)for(auto [dx,dy]:dirs){
    int a=x+dx,b=y+dy;
    if(a>=0&&a<w&&b>=0&&b<h&&g[b][a]!='#')next.emplace(a,b);
   }
   front.swap(next);
  }
  cout<<front.size()<<'\n';return 0;
 }
 bool periodic=w==h&&w%2==1&&sx==w/2&&sy==h/2;
 if(target>512&&!periodic)throw runtime_error("large extrapolation requires a centered odd square tile");
 bool edge=false;
 for(auto [dx,dy]:dirs)edge=edge||(g[mod(sy+dy,h)][mod(sx+dx,w)]!='#');
 if(!edge){cout<<(target==0)<<'\n';return 0;}
 long long residue=target%w,stop=periodic?min(target,residue+20LL*w):target;
 if(stop>2956)throw runtime_error("exact sampling would exceed the memory guard");
 int end=stop,side=2*end+3,off=end+1,center=off*side+off;
 vector<unsigned char> seen(side*side);seen[center]=1;
 vector<int> front{center},next;array<long long,2> parity{1,0};vector<long long> samples,diffs;int sides=0;
 for(int step=0;step<=end;++step){
  if(step==target||front.empty()){cout<<parity[target%2]<<'\n';return 0;}
  if(periodic&&step%w==residue){
   size_t a=samples.size();samples.push_back(parity[step%2]);
   if(a>=2)diffs.push_back(samples[a]-2*samples[a-1]+samples[a-2]);
   if(sides==15&&diffs.size()>=7&&all_of(diffs.end()-7,diffs.end(),[&](long long n){return n==diffs.back();})){
    long long m=(target-step)/w;
    // The max supported target makes the exact reachable count fit signed 64-bit.
    cout<<samples[a]+m*(samples[a]-samples[a-1])+diffs.back()*(m*(m+1)/2)<<'\n';return 0;
   }
  }
  next.clear();
  auto add=[&](int id,char tile){if(!seen[id]&&tile!='#'){seen[id]=1;next.push_back(id);}};
  for(int id:front){
   int x=id%side,y=id/side,a=mod(sx+x-off,w),b=mod(sy+y-off,h);
   if(sides!=15){
    if(x>=off+2*w)sides|=1;
    if(x<=off-2*w)sides|=2;
    if(y>=off+2*h)sides|=4;
    if(y<=off-2*h)sides|=8;
   }
   add(id+1,g[b][(a+1)%w]);add(id-1,g[b][(a+w-1)%w]);
   add(id+side,g[(b+1)%h][a]);add(id-side,g[(b+h-1)%h][a]);
  }
  front.swap(next);parity[(step+1)%2]+=front.size();
 }
 throw runtime_error("quadratic growth did not stabilize during verified sampling");
}
