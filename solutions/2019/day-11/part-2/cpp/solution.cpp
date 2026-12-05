// 2019 Day 11 Part 2: Space Police
// Original story: https://adventofcode.com/2019/day/11
// Problem: Render registration from starting white panel.
// Approach: Run with origin white and display final white cells.
// Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
// Version: 26.5.1

// Glyph data only: Benjamin Soyka, advent-of-code-ocr
// https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
// MIT License
//
// Copyright (c) 2020, 2025 Benjamin Soyka
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the "Software"), to deal in
// the Software without restriction, including without limitation the rights to
// use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
// the Software, and to permit persons to whom the Software is furnished to do so,
// subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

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
const std::map<std::string,char> glyphs={{".##.\n#..#\n#..#\n####\n#..#\n#..#",'A'},{"###.\n#..#\n###.\n#..#\n#..#\n###.",'B'},{".##.\n#..#\n#...\n#...\n#..#\n.##.",'C'},{"####\n#...\n###.\n#...\n#...\n####",'E'},{"####\n#...\n###.\n#...\n#...\n#...",'F'},{".##.\n#..#\n#...\n#.##\n#..#\n.###",'G'},{"#..#\n#..#\n####\n#..#\n#..#\n#..#",'H'},{"###\n.#.\n.#.\n.#.\n.#.\n###",'I'},{"..##\n...#\n...#\n...#\n#..#\n.##.",'J'},{"#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#",'K'},{"#...\n#...\n#...\n#...\n#...\n####",'L'},{".##.\n#..#\n#..#\n#..#\n#..#\n.##.",'O'},{"###.\n#..#\n#..#\n###.\n#...\n#...",'P'},{"###.\n#..#\n#..#\n###.\n#.#.\n#..#",'R'},{".###\n#...\n#...\n.##.\n...#\n###.",'S'},{"#..#\n#..#\n#..#\n#..#\n#..#\n.##.",'U'},{"#...\n#...\n.#.#\n..#.\n..#.\n..#.",'Y'},{"####\n...#\n..#.\n.#..\n#...\n####",'Z'}};

int main(int argc,char** argv){
 auto vm=load();std::map<Point,I> board;std::set<Point> painted;std::deque<I> q;
 if(part==2)board[{0,0}]=1;
 const std::array<Point,4> dirs={{{0,-1},{1,0},{0,1},{-1,0}}};
 I x=0,y=0,pending=-1;unsigned face=0;
 while(true){
  auto [e,v]=vm.run(q);
  if(e==halt)break;
  if(e==input){q.push_back(board[{x,y}]);continue;}
  if(v!=0&&v!=1)throw std::runtime_error("Invalid paint/turn code");
  if(pending<0)pending=v;
  else{board[{x,y}]=pending;painted.emplace(x,y);pending=-1;face=(face+(v?1:3))%4;auto [dx,dy]=dirs[face];x+=dx;y+=dy;}
 }
 if(pending>=0)throw std::runtime_error("Incomplete paint/turn pair");
 if(part==1){std::cout<<painted.size()<<'\n';return 0;}
 I l=0,r=0,t=0,b=0;bool found=false;
 for(const auto& [p,v]:board)if(v){
  if(!found){l=r=p.first;t=b=p.second;found=true;}
  l=std::min(l,p.first);r=std::max(r,p.first);t=std::min(t,p.second);b=std::max(b,p.second);
 }
 if(!found){std::cout<<'\n';return 0;}
 std::vector<std::string> rows;
 for(I j=t;j<=b;++j){std::string row;for(I i=l;i<=r;++i)row+=board[{i,j}]?'#':'.';rows.push_back(row);}
 bool raw=false;for(int i=1;i<argc;++i)if(std::string(argv[i])=="--raster")raw=true;
 if(rows.size()==6&&!raw){
  std::string answer;auto fill=[&](std::size_t i){return std::any_of(rows.begin(),rows.end(),[&](const auto& row){return row[i]=='#';});};
  for(std::size_t i=0;i<rows[0].size();){
   if(!fill(i)){++i;continue;}std::size_t j=i+1;while(j<rows[0].size()&&fill(j))++j;
   std::string s;for(const auto& row:rows){if(!s.empty())s+='\n';s+=row.substr(i,j-i);}auto m=glyphs.find(s);
   if(m==glyphs.end()){answer.clear();break;}answer+=m->second;i=j;
  }
  if(!answer.empty()){std::cout<<answer<<'\n';return 0;}
 }
 for(const auto& row:rows)std::cout<<row<<'\n';
}
