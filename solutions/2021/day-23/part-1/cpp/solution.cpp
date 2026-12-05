// 2021 Day 23 Part 1: Amphipod
// Original story: https://adventofcode.com/2021/day/23
// Problem: Find minimum energy to organize rooms.
// Approach: Dijkstra on hallway and rooms; generate legal moves and cost distance*type weight.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;
constexpr int PART=1;
int main() {
 ifstream in("input.txt");if(!in)throw runtime_error("cannot open input.txt");
 vector<string> rows;string hall(11,'.'),line;
 while(getline(in,line)){
  string v;for(char c:line)if(c=='.'||(c>='A'&&c<='D'))v+=c;
  if(v.size()==11)hall=v;
  if(v.size()==4)rows.push_back(v);
 }
 if(PART==2&&rows.size()==2)rows.insert(rows.begin()+1,{"DCBA","DBAC"});
 int n=static_cast<int>(rows.size());if(n!=2&&n!=4)throw runtime_error("invalid room depth");
 string start=hall,goal(11,'.');
 for(int i=0;i<4;++i){for(const auto& row:rows)start+=row[i];goal+=string(n,static_cast<char>('A'+i));}
 const array<int,4> door{2,4,6,8}, energy{1,10,100,1000};
 const array<int,7> stops{0,1,3,5,7,9,10};
 using Entry=pair<int,string>;
 priority_queue<Entry,vector<Entry>,greater<Entry>> q;
 unordered_map<string,int> best;best[start]=0;q.emplace(0,start);
 while(!q.empty()){
  auto [cost,s]=q.top();q.pop();if(best.at(s)!=cost)continue;
  if(s==goal){cout<<cost<<'\n';return 0;}
  auto clear=[&](int a,int b){int d=a<b?1:-1;for(int j=a+d;j!=b+d;j+=d)if(s[j]!='.')return false;return true;};
  auto slot=[&](int room,char c){int pos=-1;for(int j=0;j<n;++j){char a=s[11+room*n+j];if(a=='.')pos=j;else if(a!=c)return -1;}return pos;};
  auto push=[&](int a,int b,int k){string t=s;swap(t[a],t[b]);int d=cost+k;
   auto f=best.find(t);if(f==best.end()||d<f->second){best[t]=d;q.emplace(d,move(t));}};
  for(int j:stops)if(s[j]!='.'){
   int i=s[j]-'A',k=slot(i,s[j]);
   if(k>=0&&clear(j,door[i]))push(j,11+i*n+k,(abs(j-door[i])+k+1)*energy[i]);
  }
  for(int i=0;i<4;++i){
   int k=0;while(k<n&&s[11+i*n+k]=='.')++k;if(k==n)continue;
   int a=11+i*n+k,t=s[a]-'A';bool settled=t==i;
   for(int j=k+1;j<n&&settled;++j)settled=s[11+i*n+j]==s[a];
   if(settled)continue;
   int z=slot(t,s[a]);if(t!=i&&z>=0&&clear(door[i],door[t]))
    push(a,11+t*n+z,(k+z+2+abs(door[i]-door[t]))*energy[t]);
   for(int j:stops)if(clear(door[i],j))push(a,j,(k+1+abs(j-door[i]))*energy[t]);
  }
 }
 throw runtime_error("burrow cannot be organized");
}
