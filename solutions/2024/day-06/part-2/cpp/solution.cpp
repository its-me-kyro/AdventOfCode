// 2024 Day 6 Part 2: Guard Gallivant
// Original story: https://adventofcode.com/2024/day/6
// Problem: Count obstacle placements causing loops.
// Approach: Try visited path cells except start, simulate tracking (position,direction) repeats.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
int main(){
 std::ifstream in("input.txt");std::vector<std::string>g;
 for(std::string row;std::getline(in,row);){
  if(!row.empty()&&row.back()=='\r')row.pop_back();
  if(!row.empty())g.push_back(row);
 }
 const int h=g.size(),w=g.at(0).size(),n=h*w;
 std::vector<int> f(n*4),normal(n*4),marks(n*4);std::vector<bool> visited(n);
 int start=0,heading=0,wall_count=0,distinct=0;const std::string arrows="^>v<";
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int p=y*w+x,qs[]={y?p-w:-1,x+1<w?p+1:-1,y+1<h?p+w:-1,x?p-1:-1};
  auto d0=arrows.find(g[y][x]);if(d0!=std::string::npos){start=p;heading=d0;}
  wall_count+=g[y][x]=='#';
  for(int d=0;d<4;d++){
   int q=f[p*4+d]=qs[d];
   normal[p*4+d]=q<0?-1:g[q/w][q%w]=='#'?p*4+(d+1)%4:q*4+d;
  }
 }
 auto walk=[&](int block,int run,bool collect){
  int s=start*4+heading;
  while(s>=0&&marks[s]!=run){
   marks[s]=run;int p=s/4;
   if(collect&&!visited[p]){visited[p]=true;distinct++;}
   s=block>=0&&f[s]==block?p*4+(s+1)%4:normal[s];
  }
  return s>=0;
 };
 bool loop=walk(-1,1,true);
 if(PART==1)std::cout<<distinct<<'\n';
 else{
  int answer=loop?n-wall_count-distinct:0,run=2;
  for(int p=0;p<n;p++)if(visited[p]&&p!=start)answer+=walk(p,run++,false);
  std::cout<<answer<<'\n';
 }
}
