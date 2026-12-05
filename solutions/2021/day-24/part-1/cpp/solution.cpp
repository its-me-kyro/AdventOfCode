// 2021 Day 24 Part 1: Arithmetic Logic Unit
// Original story: https://adventofcode.com/2021/day/24
// Problem: Find largest valid 14-digit model number.
// Approach: Analyze repeated MONAD blocks as push/pop constraints on digit pairs; verify by interpreter.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using I=long long;
using Registers=array<I,4>;
using Block=vector<vector<string>>;
constexpr int PART=1;
const string regs="wxyz";
int reg(const string& name){return name.size()==1&&regs.find(name[0])!=string::npos?static_cast<int>(regs.find(name[0])):-1;}
I integer(const string& t){size_t n=0;I a=stoll(t,&n);if(n!=t.size())throw runtime_error("bad integer");return a;}
optional<I> add(I a,I b){
 const I max=numeric_limits<I>::max(),min=numeric_limits<I>::min();
 if((b>0&&a>max-b)||(b<0&&a<min-b))return nullopt;
 return a+b;
}
optional<I> mul(I a,I b){
 const I max=numeric_limits<I>::max(),min=numeric_limits<I>::min();
 if(a==0||b==0)return 0;
 if((a>0&&b>0&&a>max/b)||(a>0&&b<0&&b<min/a)||
    (a<0&&b>0&&a<min/b)||(a<0&&b<0&&a<max/b))return nullopt;
 return a*b;
}
optional<Registers> run(const Block& block,Registers r,int digit){
 for(const auto& a:block){
  const auto& op=a[0];int j=reg(a[1]);if(op=="inp"){r[j]=digit;continue;}
  int k=reg(a[2]);I v=k>=0?r[k]:integer(a[2]);
  if(op=="add"||op=="mul"){
   auto n=op=="add"?add(r[j],v):mul(r[j],v);
   if(!n)throw runtime_error("ALU value exceeds signed 64-bit range");
   r[j]=*n;
  }else if(op=="div"){
   if(v==0)return nullopt;
   if(v==-1&&r[j]==numeric_limits<I>::min())throw runtime_error("ALU division overflow");
   r[j]/=v;
  }else if(op=="mod"){if(r[j]<0||v<=0)return nullopt;r[j]%=v;
  }else r[j]=r[j]==v;
 }
 return r;
}
vector<string> tokens(const string& line){istringstream in(line);vector<string> out;for(string s;in>>s;)out.push_back(s);return out;}
optional<string> optimize(const vector<Block>& blocks){
 const vector<string> pattern={"inp w","mul x 0","add x z","mod x 26","div z DIV","add x XADD","eql x w","eql x 0","mul y 0","add y 25","mul y x","add y 1","mul z y","mul y 0","add y w","add y YADD","mul y x","add z y"};
 vector<pair<size_t,I>> pending;
 vector<tuple<size_t,size_t,I>> pairs;
 for(size_t i=0;i<blocks.size();++i){
  const auto& b=blocks[i];if(b.size()!=18)return nullopt;
  for(size_t j=0;j<b.size();++j){
   auto form=tokens(pattern[j]);if(b[j].size()!=form.size())return nullopt;
   for(size_t k=0;k<form.size();++k)if(b[j][k]!=form[k]){
    if(form[k]!="DIV"&&form[k]!="XADD"&&form[k]!="YADD")return nullopt;
    if(reg(b[j][k])>=0)return nullopt;
   }
  }
  I div=integer(b[4][2]),ax=integer(b[5][2]),ay=integer(b[15][2]);
  if(ay<0||ay>16)return nullopt;
  if(div==1&&ax>=10)pending.emplace_back(i,ay);
  else if(div==26&&ax<0&&!pending.empty()){
   auto [j,v]=pending.back();pending.pop_back();pairs.emplace_back(j,i,v+ax);
  }else return nullopt;
 }
 if(!pending.empty())return nullopt;
 string out(blocks.size(),'0');
 for(auto [j,i,delta]:pairs){
  if(delta< -8||delta>8)throw runtime_error("no accepted model number");
  I lo=max<I>(1,1-delta),hi=min<I>(9,9-delta),a=PART==1?hi:lo;
  out[j]=static_cast<char>('0'+a);out[i]=static_cast<char>('0'+a+delta);
 }
 return out;
}
int main(){
 ifstream in("input.txt");if(!in)throw runtime_error("cannot open input.txt");
 const vector<string> ops={"add","mul","div","mod","eql"};
 vector<Block> blocks;
 for(string line;getline(in,line);){
  auto a=tokens(line);if(a.empty())continue;
  if(a[0]=="inp"){if(a.size()!=2)throw runtime_error("invalid inp");blocks.emplace_back();}
  else if(a.size()!=3||find(ops.begin(),ops.end(),a[0])==ops.end())throw runtime_error("invalid opcode");
  if(blocks.empty()||reg(a[1])<0)throw runtime_error("bad register or missing input");
  if(a.size()==3&&reg(a[2])<0)integer(a[2]);
  blocks.back().push_back(move(a));
 }
 if(blocks.empty())throw runtime_error("empty ALU program");
 auto best=optimize(blocks);
 if(!best){
  set<pair<size_t,Registers>> dead;size_t attempts=0;
  function<optional<string>(size_t,Registers)> search=[&](size_t i,Registers r)->optional<string>{
   if(i==blocks.size())return r[3]==0?optional<string>(""):nullopt;
   auto key=make_pair(i,r);if(dead.count(key))return nullopt;
   if(++attempts>250000)throw runtime_error("generic ALU search exceeded 250000 states");
   for(int j=0;j<9;++j){int k=PART==1?9-j:j+1;
    if(auto s=run(blocks[i],r,k))if(auto t=search(i+1,*s))return char('0'+k)+*t;
   }
   dead.insert(key);return nullopt;
  };
  best=search(0,Registers{});
 }
 if(!best)throw runtime_error("no accepted model number");
 Registers z{};
 for(size_t i=0;i<blocks.size();++i){
  auto r=run(blocks[i],z,(*best)[i]-'0');
  if(!r)throw runtime_error("candidate failed independent ALU execution");
  z=*r;
 }
 if(z[3]!=0)throw runtime_error("candidate failed independent ALU execution");
 cout<<*best<<'\n';
}
