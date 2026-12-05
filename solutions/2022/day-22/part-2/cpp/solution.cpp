// 2022 Day 22 Part 2: Monkey Map
// Original story: https://adventofcode.com/2022/day/22
// Problem: Walk folded cube.
// Approach: Infer face size/net orientations in 3D; map edge coordinates and headings to adjacent face, then simulate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=2;
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using P=std::pair<int,int>;
using V=std::array<int,3>;
using O=std::array<V,3>;
const std::array<P,4> dirs={P{0,1},{1,0},{0,-1},{-1,0}};
V neg(V a){for(auto& x:a)x=-x;return a;}
int mod(int x,int n){x%=n;return x<0?x+n:x;}
int main(){
 std::ifstream in("input.txt");std::vector<std::string> lines;std::string s;
 while(std::getline(in,s)){if(!s.empty()&&s.back()=='\r')s.pop_back();lines.push_back(s);}
 while(!lines.empty()&&lines.back().empty())lines.pop_back();
 if(lines.size()<3)throw std::runtime_error("missing board or moves");
 std::string path=lines.back();lines.pop_back();lines.pop_back();
 std::map<P,char> g;int h=static_cast<int>(lines.size()),w=0;
 for(int r=0;r<h;r++){
  w=std::max(w,static_cast<int>(lines[r].size()));
  for(int c=0;c<static_cast<int>(lines[r].size());c++)if(lines[r][c]=='.'||lines[r][c]=='#')g[{r,c}]=lines[r][c];
 }
 if(g.empty())throw std::runtime_error("empty map");
 int r=g.begin()->first.first,c=0,d=0;while(g.count({r,c})==0||g.at({r,c})!='.'){if(++c==w)throw std::runtime_error("missing start");}
 int offR=r,offC=std::numeric_limits<int>::max(),n=0;
 for(auto& kv:g)offC=std::min(offC,kv.first.second);
 auto face=[&](int y,int x){return P{(y-offR)/n,(x-offC)/n};};
 std::map<P,O> ori;std::map<V,P> by_normal;
 if(PART==2){
  n=static_cast<int>(std::sqrt(g.size()/6));
  if(!n||6ull*n*n!=g.size())throw std::runtime_error("map is not six equal square faces");
  std::map<P,int> area;for(auto& [p,ch]:g){(void)ch;++area[face(p.first,p.second)];}
  if(area.size()!=6||std::any_of(area.begin(),area.end(),[&](auto& x){return x.second!=n*n;}))throw std::runtime_error("incomplete cube faces");
  P start=face(r,c);ori[start]={V{1,0,0},V{0,1,0},V{0,0,1}};std::queue<P> q;q.push(start);
  while(!q.empty()){
   P f=q.front();q.pop();auto [u,v,z]=ori.at(f);
   const std::array<O,4> folds={O{neg(z),v,u},O{u,neg(z),v},O{z,v,neg(u)},O{u,z,neg(v)}};
   for(int i=0;i<4;i++){
    auto [a,b]=dirs[i];P nb={f.first+a,f.second+b};if(!area.count(nb))continue;
    if(ori.count(nb)){if(ori[nb]!=folds[i])throw std::runtime_error("inconsistent cube fold");}
    else{ori[nb]=folds[i];q.push(nb);}
   }
  }
  for(auto& [f,o]:ori)by_normal[o[2]]=f;
  if(by_normal.size()!=6)throw std::runtime_error("not a cube net");
 }
 auto warp=[&](int r,int c,int d){
  auto [u,v,z]=ori.at(face(r,c));const auto f=by_normal.at(std::array<V,4>{u,v,neg(u),neg(v)}[d]);
  const auto& o=ori.at(f);const std::array<V,4> dest={o[0],o[1],neg(o[0]),neg(o[1])};
  int nd=static_cast<int>(std::find(dest.begin(),dest.end(),neg(z))-dest.begin());if(nd==4)throw std::runtime_error("invalid heading");
  const auto oldAxis=d%2?u:v,newAxis=nd%2?o[0]:o[1];
  int t=d%2?(c-offC)%n:(r-offR)%n;
  if(newAxis==neg(oldAxis))t=n-1-t;else if(newAxis!=oldAxis)throw std::runtime_error("mismatched edge axes");
  const auto [y,x]=std::array<P,4>{P{t,0},{0,t},{t,n-1},{n-1,t}}[nd];
  return std::make_tuple(offR+f.first*n+y,offC+f.second*n+x,nd);
 };
 for(std::size_t i=0;i<path.size();){
  char ch=path[i];if(ch=='R'||ch=='L'){d=mod(d+(ch=='R'?1:-1),4);i++;continue;}
  if(std::isspace(static_cast<unsigned char>(ch))){i++;continue;}
  if(!std::isdigit(static_cast<unsigned char>(ch)))throw std::runtime_error("invalid path");
  std::size_t j=i;while(j<path.size()&&std::isdigit(static_cast<unsigned char>(path[j])))++j;
  long long steps=std::stoll(path.substr(i,j-i));i=j;
  while(steps--){
   auto [dy,dx]=dirs[d];int y=r+dy,x=c+dx,nd=d;
   if(!g.count({y,x})){
    if(PART==2)std::tie(y,x,nd)=warp(r,c,d);
    else{while(!g.count({mod(y,h),mod(x,w)})){y+=dy;x+=dx;}y=mod(y,h);x=mod(x,w);}
   }
   if(g.at({y,x})=='#')break;
   r=y;c=x;d=nd;
  }
 }
 std::cout<<1000ll*(r+1)+4ll*(c+1)+d<<'\n';
}
