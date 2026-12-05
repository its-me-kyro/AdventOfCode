// 2023 Day 10 Part 1: Pipe Maze
// Original story: https://adventofcode.com/2023/day/10
// Problem: Find maximum distance on closed pipe loop.
// Approach: Determine start connections and trace loop; distance is half loop length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int mask(char c) {
    switch(c) {
        case '|': return 5; case '-': return 10; case 'L': return 3;
        case 'J': return 9; case '7': return 12; case 'F': return 6;
        default: return 0;
    }
}
int main() {
    constexpr int part=1;
    std::ifstream in("input.txt");
    std::vector<std::string> g; std::string line;
    while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();g.push_back(line);}
    const int h=g.size(),w=g.at(0).size();
    int sy=-1,sx=-1;
    for(int y=0;y<h;++y)for(int x=0;x<w;++x)if(g[y][x]=='S'){sy=y;sx=x;}
    if(sy<0)throw std::runtime_error("no start");
    const int dy[]={-1,0,1,0},dx[]={0,1,0,-1};
    auto edges=[&](int y,int x){return y>=0&&y<h&&x>=0&&x<w?mask(g[y][x]):0;};
    std::vector<int> ways;
    for(int d=0;d<4;++d)if(edges(sy+dy[d],sx+dx[d])&(1<<((d+2)%4)))ways.push_back(d);
    if(ways.size()!=2)throw std::runtime_error("start does not have two connections");
    std::vector<std::vector<bool>> seen(h,std::vector<bool>(w));
    int y=sy,x=sx,d=ways[0]; long long length=0,area=0;
    seen[y][x]=true;
    for(;;){
        int a=y+dy[d],b=x+dx[d];
        area+=1LL*x*a-1LL*b*y;++length;
        int back=(d+2)%4;
        if(a==sy&&b==sx){if(back!=ways[1])throw std::runtime_error("bad return to start");break;}
        int e=edges(a,b);
        if(!(e&(1<<back))||seen[a][b])throw std::runtime_error("broken loop");
        seen[a][b]=true;
        for(int k=0;k<4;++k)if(k!=back&&(e&(1<<k)))d=k;
        y=a;x=b;
    }
    std::cout<<(part==1?length/2:(std::llabs(area)-length+2)/2)<<'\n';
}
