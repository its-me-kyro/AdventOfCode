// 2019 Day 15 Part 1: Oxygen System
// Original story: https://adventofcode.com/2019/day/15
// Problem: Find shortest path to oxygen system.
// Approach: Explore maze by cloning VM state or DFS with reverse moves; BFS on mapped cells.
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
constexpr int part=1;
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

struct At{I x,y,d;Machine vm;};
int main(){
 const std::array<Point,4> moves={{{0,-1},{0,1},{-1,0},{1,0}}};
 std::queue<At> todo;todo.push({0,0,0,load()});std::map<Point,I> board{{{0,0},1}};
 Point oxygen{};I shortest=-1;
 while(!todo.empty()){
  auto node=std::move(todo.front());todo.pop();
  for(unsigned i=0;i<moves.size();++i){
   auto [dx,dy]=moves[i];Point to{node.x+dx,node.y+dy};if(board.count(to))continue;
   auto reply=node.vm;std::deque<I> q{I(i+1)};auto [e,s]=reply.run(q);
   if(e!=out||s<0||s>2)throw std::runtime_error("Invalid droid response");
   board[to]=s;
   if(s){todo.push({to.first,to.second,node.d+1,std::move(reply)});if(s==2){oxygen=to;shortest=node.d+1;}}
  }
 }
 if(shortest<0)throw std::runtime_error("Oxygen system not found");
 if(part==1){std::cout<<shortest<<'\n';return 0;}
 std::set<Point> seen{oxygen};std::queue<std::pair<Point,I>> wave;wave.push({oxygen,0});I answer=0;
 while(!wave.empty()){auto [p,d]=wave.front();wave.pop();answer=d;
  for(auto [dx,dy]:moves){Point to{p.first+dx,p.second+dy};auto i=board.find(to);if(i!=board.end()&&i->second&&seen.insert(to).second)wave.push({to,d+1});}
 }
 std::cout<<answer<<'\n';
}
