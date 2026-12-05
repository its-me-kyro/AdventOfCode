// 2024 Day 4 Part 1: Ceres Search
// Original story: https://adventofcode.com/2024/day/4
// Problem: Count XMAS occurrences in eight grid directions.
// Approach: For each starting cell check four letters along each direction within bounds.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
int main(){
 std::ifstream in("input.txt");
 std::vector<std::string> g;
 for(std::string line;std::getline(in,line);){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  if(!line.empty())g.push_back(line);
 }
 if(g.empty()){std::cout<<0<<'\n';return 0;}
 int h=g.size(),w=g[0].size(),answer=0;
 auto valid=[](char a,char b){return (a=='M'&&b=='S')||(a=='S'&&b=='M');};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  if(PART==1&&g[y][x]=='X')for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){
   if(!dy&&!dx)continue;
   bool match=true;
   for(int i=1;i<4;i++){
    int ny=y+i*dy,nx=x+i*dx;
    if(ny<0||ny>=h||nx<0||nx>=w||g[ny][nx]!="XMAS"[i]){match=false;break;}
   }
   answer+=match;
  }
  if(PART==2&&x>0&&x+1<w&&y>0&&y+1<h&&g[y][x]=='A')
   answer+=valid(g[y-1][x-1],g[y+1][x+1])&&valid(g[y-1][x+1],g[y+1][x-1]);
 }
 std::cout<<answer<<'\n';
}
