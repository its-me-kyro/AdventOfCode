// 2023 Day 20 Part 2: Pulse Propagation
// Original story: https://adventofcode.com/2023/day/20
// Problem: Find first low pulse to rx.
// Approach: Detect full network cycles or analyze independent feeder periods/phases and combine congruences, verify topology.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <deque>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
constexpr int part=2;
using I=long long;
using Path=vector<int>;
using Event=pair<Path,bool>;
struct Module {char kind;vector<string> dest;};
struct Pulse {string source,dest;bool value;Path path;};
struct Result {array<I,2> counts{};bool low=false;map<string,vector<Event>> events;};
map<string,Module> modules;
map<string,vector<string>> incoming;
map<string,bool> flip;
map<string,map<string,bool>> mem;

Result press(const string& track=""){
 deque<Pulse> queue{{"button","broadcaster",false,{}}};Result out;int visited=0;
 while(!queue.empty()){
  if(++visited>1000000)throw runtime_error("press did not quiesce within the event guard");
  Pulse p=move(queue.front());queue.pop_front();
  ++out.counts[p.value];out.low=out.low||(p.dest=="rx"&&!p.value);
  if(p.dest==track)out.events[p.source].push_back({p.path,p.value});
  auto it=modules.find(p.dest);if(it==modules.end())continue;
  const auto &m=it->second;
  if(m.kind=='%'){
   if(p.value)continue;
   p.value=flip[p.dest]=!flip[p.dest];
  }else if(m.kind=='&'){
   auto &inputs=mem[p.dest];inputs[p.source]=p.value;
   p.value=!all_of(inputs.begin(),inputs.end(),[](const auto& x){return x.second;});
  }
  for(size_t i=0;i<m.dest.size();++i){
   Path path=p.path;
   if(!track.empty())path.push_back(int(i));
   queue.push_back({p.dest,m.dest[i],p.value,move(path)});
  }
 }
 return out;
}
string state(const vector<string>& names){
 string out;
 for(const auto &n:names){
  if(flip.count(n))out+=flip.at(n)?'1':'0';
  if(mem.count(n))for(const auto &[_,b]:mem.at(n))out+=b?'1':'0';
 }
 return out;
}
using Cones=map<string,vector<string>>;
optional<pair<string,Cones>> decomposition(){
 if(incoming["rx"].size()!=1||!incoming["broadcaster"].empty())return nullopt;
 auto gate=incoming["rx"][0];
 if(!mem.count(gate)||incoming[gate].empty())return nullopt;
 set<string> used;Cones branches;
 for(const auto &s:incoming[gate]){
  set<string> cone;vector<string> todo{s};
  while(!todo.empty()){
   string n=move(todo.back());todo.pop_back();
   if(n==gate)return nullopt;
   if(n=="broadcaster"||!cone.insert(n).second)continue;
   const auto &ps=incoming[n];todo.insert(todo.end(),ps.begin(),ps.end());
  }
  for(const auto &n:cone)if(!used.insert(n).second)return nullopt;
  branches[s]={cone.begin(),cone.end()};
 }
 return make_pair(gate,branches);
}
I mod(I x,I m){I a=x%m;return a<0?a+m:a;}
I addmod(I a,I b,I m){return a>=m-b?a-(m-b):a+b;}
I mulmod(I a,I b,I m){
 a=mod(a,m);b=mod(b,m);I result=0;
 while(b){if(b&1)result=addmod(result,a,m);b/=2;if(b)a=addmod(a,a,m);}
 return result;
}
I inverse(I a,I m){
 I rr=m,r=mod(a,m),ss=0,s=1;
 while(r){
  I q=rr/r,v=rr%r,u=mod(ss-mulmod(q,s,m),m);
  rr=r;r=v;ss=s;s=u;
 }
 return ss;
}
optional<pair<I,I>> crt(I a,I m,I b,I n){
 I g=gcd(m,n),delta=b-a;
 if(delta%g)return nullopt;
 I q=n/g;
 if(m>numeric_limits<I>::max()/q)throw overflow_error("combined period exceeds signed 64-bit");
 I k=q==1?0:mulmod(delta/g,inverse(m/g,q),q);
 return make_pair(a+m*k,m*q);
}
bool precedes(const Path&a,const Path&b){return a.size()==b.size()?a<b:a.size()<b.size();}
struct Step {bool initial;vector<Event> events;};
I firstLow(){
 auto plan=decomposition();
 if(!plan){
  set<string> seen;vector<string> names;
  for(const auto &[s,_]:modules)names.push_back(s);
  for(I i=1;;++i){
   if(!seen.insert(state(names)).second)return -1;
   if(press().low)return i;
  }
 }
 const auto &[gate,branches]=*plan;
 map<string,map<string,I>> seen;
 map<string,vector<Step>> hist;
 map<string,pair<I,I>> cyc;
 I i=0;
 for(;;++i){
  for(const auto &[s,ns]:branches)if(!cyc.count(s)){
   const string key=state(ns)+(mem.at(gate).at(s)?"1":"0");
   auto &a=seen[s];const auto it=a.find(key);
   if(it==a.end())a[key]=i;else cyc[s]={it->second,i-it->second};
  }
  if(cyc.size()==branches.size())break;
  auto starts=mem.at(gate);auto res=press(gate);
  if(res.low)return i+1;
  for(const auto &[s,_]:branches)hist[s].push_back({starts[s],move(res.events[s])});
 }
 I lower=i+1,best=-1;map<pair<string,Path>,vector<I>> allowed;
 for(const auto &[trigger,cycle]:cyc){
  auto [start,period]=cycle;
  for(I j=start;j<start+period;++j)for(const auto &[rank,val]:hist[trigger][j].events){
   if(!val)continue;
   vector<pair<I,vector<I>>> rules;bool valid=true;
   for(const auto &[s,other]:cyc)if(s!=trigger){
    auto [base,n]=other;
    auto [cached,inserted]=allowed.try_emplace({s,rank});
    auto &residues=cached->second;
    if(inserted)for(I u=base;u<base+n;++u){
     bool high=hist[s][u].initial;
     for(const auto &[key,pulse]:hist[s][u].events){if(!precedes(key,rank))break;high=pulse;}
     if(high)residues.push_back((u+1)%n);
    }
    if(residues.empty()){valid=false;break;}
    if(I(residues.size())<n)rules.emplace_back(n,residues);
   }
   if(!valid)continue;
   sort(rules.begin(),rules.end(),[](const auto&a,const auto&b){return a.second.size()<b.second.size();});
   set<pair<I,I>> states{{(j+1)%period,period}};
   for(const auto &[n,rs]:rules){
    set<pair<I,I>> next;
    for(const auto &[a,m]:states)for(I b:rs){auto x=crt(a,m,b,n);if(x)next.insert(*x);}
    states.swap(next);if(states.empty())break;
   }
   for(const auto &[a,m]:states){
    I gap=max(I(0),lower-a),k=gap/m+(gap%m!=0);
    if(k>(numeric_limits<I>::max()-a)/m)throw overflow_error("answer exceeds signed 64-bit");
    I candidate=a+k*m;
    if(best<0||candidate<best)best=candidate;
   }
  }
 }
 return best;
}
int main(int argc,char**argv){
 ifstream in("input.txt");string line;
 while(getline(in,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  if(line.empty())continue;
  size_t at=line.find(" -> ");if(at==string::npos)throw runtime_error("invalid module");
  string n=line.substr(0,at);char kind='b';
  if(n[0]=='%'||n[0]=='&'){kind=n[0];n.erase(0,1);}
  string rest=line.substr(at+4);replace(rest.begin(),rest.end(),',',' ');
  istringstream dest(rest);vector<string> outs;string s;
  while(dest>>s){outs.push_back(s);auto &v=incoming[s];if(find(v.begin(),v.end(),n)==v.end())v.push_back(n);}
  modules.emplace(n,Module{kind,move(outs)});
 }
 for(const auto &[n,m]:modules){
  if(m.kind=='%')flip[n]=false;
  if(m.kind=='&'){mem[n];for(const auto &src:incoming[n])mem[n][src]=false;}
 }
 if(part==1){
  if(argc!=1&&(argc!=3||string(argv[1])!="--presses"))throw runtime_error("use --presses N");
  I count=argc==3?stoll(argv[2]):1000,l=0,h=0;
  if(count<0)throw runtime_error("negative count");
  while(count--){
   auto r=press();
   if(l>numeric_limits<I>::max()-r.counts[0]||h>numeric_limits<I>::max()-r.counts[1])
    throw overflow_error("pulse counts exceed signed 64-bit");
   l+=r.counts[0];h+=r.counts[1];
  }
  if(h&&l>numeric_limits<I>::max()/h)throw overflow_error("pulse count product exceeds signed 64-bit");
  cout<<l*h<<'\n';
 }else cout<<firstLow()<<'\n';
}
