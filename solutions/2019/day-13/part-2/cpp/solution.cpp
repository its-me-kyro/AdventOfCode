// 2019 Day 13 Part 2: Care Package
// Original story: https://adventofcode.com/2019/day/13
// Problem: Win game automatically.
// Approach: Set memory zero to two; feed sign(ballX-paddleX) when input requested and track score.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using I=long long;using Point=std::pair<I,I>;
constexpr int part=2;
enum Event{halt,input,out};
struct Machine{
 std::unordered_map<I,I> m;I ip=0,base=0;
 I get(I a) const{if(a<0)throw std::runtime_error("Negative memory address");auto i=m.find(a);return i==m.end()?0:i->second;}
 std::pair<Event,I> run(std::deque<I>& q){
  constexpr I power[]={0,100,1000,10000};
  while(true){
   I ins=get(ip),op=ins%100;
   auto addr=[&](int k,bool wr=false){I mode=ins/power[k]%10,raw=get(ip+k),a;
    if(mode==0)a=raw;else if(mode==2)a=raw+base;else if(mode==1&&!wr)a=ip+k;else throw std::runtime_error("Invalid parameter mode");
    if(a<0)throw std::runtime_error("Negative memory address");
    return a;};
   auto read=[&](int k){return get(addr(k));};
   if(op==99)return {halt,0};
   if(op==1||op==2||op==7||op==8){
    I a=read(1),b=read(2);m[addr(3,true)]=op==1?a+b:op==2?a*b:op==7?I(a<b):I(a==b);ip+=4;
   }else if(op==3){if(q.empty())return {input,0};m[addr(1,true)]=q.front();q.pop_front();ip+=2;
   }else if(op==4){I a=read(1);ip+=2;return {out,a};
   }else if(op==5||op==6){ip=((read(1)!=0)==(op==5))?read(2):ip+3;
   }else if(op==9){base+=read(1);ip+=2;}
   else throw std::runtime_error("Invalid opcode");
  }
 }
};
Machine load(){std::ifstream f("input.txt");Machine vm;std::string s;I i=0;while(std::getline(f,s,','))vm.m[i++]=std::stoll(s);return vm;}

int main(){
 auto vm=load();if(part==2)vm.m[0]=2;
 std::deque<I> q;std::map<Point,I> board;std::vector<I> triple;I score=0,pad=0,ball=0;
 while(true){
  auto [e,v]=vm.run(q);
  if(e==halt)break;
  if(e==input){if(part==1)throw std::runtime_error("Unexpected joystick request");q.push_back((ball>pad)-(ball<pad));continue;}
  triple.push_back(v);
  if(triple.size()==3){I x=triple[0],y=triple[1],t=triple[2];triple.clear();if(x==-1&&y==0){score=t;continue;}
   board[{x,y}]=t;if(t==3)pad=x;if(t==4)ball=x;}
 }
 if(!triple.empty())throw std::runtime_error("Incomplete arcade output triple");
 if(part==2)std::cout<<score<<'\n';else std::cout<<std::count_if(board.begin(),board.end(),[](const auto& p){return p.second==2;})<<'\n';
}
