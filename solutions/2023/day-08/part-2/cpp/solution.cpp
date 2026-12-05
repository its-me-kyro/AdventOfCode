// 2023 Day 8 Part 2: Haunted Wasteland
// Original story: https://adventofcode.com/2023/day/8
// Problem: Find simultaneous Z-ending visits from A-ending nodes.
// Approach: Detect cycles of node/instruction states, combine valid residues via CRT; LCM only if structure permits.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
constexpr int PART=2;
using U=std::uint64_t;
using Edges=std::map<std::string,std::array<std::string,2>>;
struct Orbit{U mu,period;std::set<U> hits,res;};
bool end(const std::string& s,char c){return !s.empty()&&s.back()==c;}
Orbit orbit(const Edges& graph,const std::string& dir,std::string n,bool ghost){
 const U len=dir.size();U t=0;std::map<std::pair<std::string,U>,U> seen;std::set<U> hits,res;
 while(seen.emplace(std::make_pair(n,t%len),t).second){
  if(ghost?end(n,'Z'):n=="ZZZ")hits.insert(t);
  n=graph.at(n)[dir[t%len]=='R'];++t;
 }
 U mu=seen.at({n,t%len}),per=t-mu;
 for(U h:hits)if(h>=mu)res.insert(h%per);
 return {mu,per,std::move(hits),std::move(res)};
}
U add_mod(U a,U b,U m){return a>=m-b?a-(m-b):a+b;}
U sub_mod(U a,U b,U m){return a>=b?a-b:m-(b-a);}
U mul_mod(U a,U b,U m){
 a%=m;U c=0;
 while(b){if(b&1)c=add_mod(c,a,m);a=add_mod(a,a,m);b>>=1;}
 return c;
}
U inverse(U a,U m){
 if(m==1)return 0;
 U r=m,s=a%m,x=0,y=1;
 while(s){
  const U q=r/s,n=r%s,z=sub_mod(x,mul_mod(q,y,m),m);
  r=s;s=n;x=y;y=z;
 }
 return x;
}
int main(){
 std::ifstream in("input.txt");std::string dir,line;
 if(!(in>>dir)||dir.find_first_not_of("LR")!=std::string::npos)throw std::runtime_error("invalid instructions");
 Edges graph;
 while(std::getline(in,line)){
  for(char& c:line)if(c=='='||c=='('||c==')'||c==',')c=' ';
  std::istringstream ss(line);std::string a,b,c;
  if(!(ss>>a))continue;
  if(!(ss>>b>>c))throw std::runtime_error("invalid node");
  graph[a]={b,c};
 }
 if(PART==1){
  auto o=orbit(graph,dir,"AAA",false);
  if(o.hits.empty())std::cout<<-1<<'\n';else std::cout<<*o.hits.begin()<<'\n';
  return 0;
 }
 std::vector<Orbit> paths;U bound=0;
 for(const auto& kv:graph)if(end(kv.first,'A')){paths.push_back(orbit(graph,dir,kv.first,true));bound=std::max(bound,paths.back().mu);}
 if(paths.empty())throw std::runtime_error("no starts");
 for(U t=0;t<bound;++t){
  if(std::all_of(paths.begin(),paths.end(),[=](const Orbit& o){return t<o.mu?o.hits.count(t):o.res.count(t%o.period);})){
   std::cout<<t<<'\n';return 0;
  }
 }
 U m=1;std::set<U> classes{0};const U max=std::numeric_limits<U>::max();
 for(const auto& o:paths){
  U g=std::gcd(m,o.period),q=o.period/g,v=inverse(m/g,q);
  if(m>max/q)throw std::overflow_error("combined period outside uint64");
  std::set<U> next;
  for(U a:classes)for(U b:o.res){
   U r=a%o.period;
   if(r%g!=b%g)continue;
   U d=sub_mod(b,r,o.period),k=mul_mod(d/g,v,q);
   next.insert(a+m*k);
  }
  m*=q;classes=std::move(next);
  if(classes.empty()){std::cout<<-1<<'\n';return 0;}
 }
 U best=max;bool found=false;
 for(U a:classes){
  if(a<bound){U delta=bound-a,k=delta/m+(delta%m!=0);if(k>(max-a)/m)continue;a+=k*m;}
  best=std::min(best,a);found=true;
 }
 if(!found)throw std::overflow_error("answer outside uint64");
 std::cout<<best<<'\n';
}
