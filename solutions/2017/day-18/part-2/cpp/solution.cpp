// 2017 Day 18 Part 2: Duet
// Original story: https://adventofcode.com/2017/day/18
// Problem: Count sends by program 1 in two communicating programs.
// Approach: Run two register machines with queues until both blocked or terminated.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <cstdint>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using Int=std::int64_t;
struct Instruction {std::string op,x,y;};
struct Program {
 std::map<std::string,Int> regs;
 std::deque<Int> q;Int pc=0,sent=0;std::optional<Int> sound,recovered;
 explicit Program(Int id){regs["p"]=id;}
 Int value(const std::string& token){
   if(token.empty())return 0;
   if(token.front()>='a'&&token.front()<='z')return regs[token];
   return std::stoll(token);
 }
 bool step(const std::vector<Instruction>& code,Program* peer=nullptr){
  if(pc<0||static_cast<std::size_t>(pc)>=code.size())return false;
  const auto& [op,x,arg]=code[static_cast<std::size_t>(pc)];
  Int y=value(arg), jump=1;
  if(op=="snd"){
   sound=value(x);
   if(peer){peer->q.push_back(*sound);++sent;}
  }else if(op=="rcv"){
   if(peer){if(q.empty())return false;regs[x]=q.front();q.pop_front();}
   else if(value(x)!=0){recovered=sound;return false;}
  }else if(op=="set")regs[x]=y;
  else if(op=="add")regs[x]+=y;
  else if(op=="mul")regs[x]*=y;
  else if(op=="mod")regs[x]%=y;
  else if(op=="jgz"&&value(x)>0)jump=y;
  pc+=jump;
  return true;
 }
};
int main(){
 std::ifstream in("input.txt");std::string line;std::vector<Instruction> code;
 while(std::getline(in,line)){std::istringstream row(line);Instruction x;if(row>>x.op>>x.x){row>>x.y;code.push_back(x);}}
 Program a(0),b(1);
 if(PART==1){
   while(a.step(code)){}
   if(!a.recovered)throw std::runtime_error("No sound recovered");
   std::cout<<*a.recovered<<'\n';
 }else{
   for(;;){bool x=a.step(code,&b),y=b.step(code,&a);if(!x&&!y)break;}
   std::cout<<b.sent<<'\n';
 }
}
