// 2018 Day 21 Part 2: Chronal Conversion
// Original story: https://adventofcode.com/2018/day/21
// Problem: Find initial r0 giving longest run before halt.
// Approach: Collect comparison values until repeat; return last unique, optimizing verified loops.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
using N=long long;using R=array<N,6>;
struct Ins{string o;N a,b,c;};
int main(){
 ifstream in("input.txt");string token;int ip;in>>token>>ip;
 vector<Ins> p;Ins ins;while(in>>ins.o>>ins.a>>ins.b>>ins.c)p.push_back(ins);
 const set<string> ra{"addr","addi","mulr","muli","banr","bani","borr","bori","setr","gtri","gtrr","eqri","eqrr"};
 const set<string> rb{"addr","mulr","banr","borr","gtir","gtrr","eqir","eqrr"};
 N probe=-1,watch=-1,flag=-1,len=p.size();
 for(N i=0;i<len;i++){auto [o,a,b,c]=p[i];if(o=="eqrr"&&((a==0)!=(b==0))){if(probe>=0)throw runtime_error("multiple register-zero probes");probe=i;watch=a?a:b;flag=c;}}
 auto eq=[](const Ins& j,string o,N a,N b,N c){return j.o==o&&j.a==a&&j.b==b&&j.c==c;};
 if(ip==0||probe<0||probe+3!=len||(!eq(p[probe+1],"addr",flag,ip,ip)&&!eq(p[probe+1],"addr",ip,flag,ip)))throw runtime_error("expected a final halt probe");
 for(N i=0;i<len;i++){auto [o,a,b,c]=p[i];if(c==0||(i!=probe&&((ra.count(o)&&!a)||(rb.count(o)&&!b))))throw runtime_error("register zero used outside probe");}
 map<N,array<N,4>> fast;
 for(N i=0;i+9<len;i++){
  const Ins *s=&p[i];const N q=s[0].c,t=s[1].c,k=s[2].b,d=s[3].b;
  if(set<N>{q,t,d,ip}.size()!=4||k<=0||s[0].o!="seti"||s[0].a!=0)continue;
  if(!eq(s[1],"addi",q,1,t)||!eq(s[2],"muli",t,k,t)||!eq(s[3],"gtrr",t,d,t)||(!eq(s[4],"addr",t,ip,ip)&&!eq(s[4],"addr",ip,t,ip)))continue;
  if(!eq(s[5],"addi",ip,1,ip)||s[6].o!="seti"||s[6].a!=i+8||s[6].c!=ip||!eq(s[7],"addi",q,1,q))continue;
  if(s[8].o!="seti"||s[8].a!=i||s[8].c!=ip||s[9].o!="setr"||s[9].a!=q||s[9].c!=d)continue;
  fast[i]={q,t,k,d};
 }
 R r{};set<R> states;set<N> values;optional<N> last;
 for(N pc=0;pc>=0&&pc<len;pc=r[ip]+1){
  r[ip]=pc;const auto [o,a,b,c]=p[pc];
  if(pc==probe){
   const N val=r[watch];if(PART==1){cout<<val<<'\n';return 0;}
   if(!states.insert(r).second){cout<<*last<<'\n';return 0;}
   if(values.insert(val).second)last=val;
   r[c]=0;
  }else if(auto it=fast.find(pc);it!=fast.end()&&r[it->second[3]]>=0){
   auto[q,t,k,d]=it->second;r[q]=r[d]/k;r[t]=1;r[d]=r[q];r[ip]=pc+9;
  }else{
   const N x=ra.count(o)?r.at(a):a,y=rb.count(o)?r.at(b):b;const string k=o.substr(0,3);
   if(k=="add")r.at(c)=x+y;else if(k=="mul")r.at(c)=x*y;else if(k=="ban")r.at(c)=x&y;
   else if(k=="bor")r.at(c)=x|y;else if(k=="set")r.at(c)=x;else if(k=="gti"||k=="gtr")r.at(c)=x>y;
   else if(k=="eqi"||k=="eqr")r.at(c)=x==y;else throw runtime_error("bad operation");
  }
 }
 if(PART==2&&last){cout<<*last<<'\n';return 0;}
 throw runtime_error("no reachable comparison");
}
