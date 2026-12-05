// 2024 Day 20 Part 1: Race Condition
// Original story: https://adventofcode.com/2024/day/20
// Problem: Count shortcuts up to two steps saving threshold time.
// Approach: BFS distances from start/end; enumerate endpoints within Manhattan radius and compare total cost.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
int main(int argc,char** argv){
    constexpr int part=1, limit=part==1?2:20;
    long long saving=100;
    if(argc==3 && std::string(argv[1])=="--saving") saving=std::stoll(argv[2]);
    std::ifstream in("input.txt");
    std::vector<std::string> grid;
    std::string line; int w=0;
    while(std::getline(in,line)){
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        w=std::max(w,static_cast<int>(line.size()));grid.push_back(line);
    }
    const int h=static_cast<int>(grid.size());
    int s=-1,e=-1;
    for(int r=0;r<h;++r)for(int c=0;c<static_cast<int>(grid[r].size());++c){
        if(grid[r][c]=='S')s=r*w+c;
        if(grid[r][c]=='E')e=r*w+c;
    }
    if(s<0||e<0)throw std::invalid_argument("missing endpoint");
    const int dr[]={1,-1,0,0},dc[]={0,0,1,-1};
    auto bfs=[&](int src){
        std::vector<int> d(h*w,-1),q{src};d[src]=0;
        for(std::size_t i=0;i<q.size();++i){
            int k=q[i];
            for(int j=0;j<4;++j){
                int r=k/w+dr[j],c=k%w+dc[j];
                if(r<0||r>=h||c<0||c>=static_cast<int>(grid[r].size())||grid[r][c]=='#')continue;
                int n=r*w+c;
                if(d[n]<0){d[n]=d[k]+1;q.push_back(n);}
            }
        }
        return d;
    };
    auto a=bfs(s),b=bfs(e);
    if(a[e]<0)throw std::invalid_argument("no ordinary route from S to E");
    long long ans=0;
    for(int k=0;k<h*w;++k)if(a[k]>=0){
        for(int i=-limit;i<=limit;++i){
            int y=k/w+i,l=limit-std::abs(i);
            if(y<0||y>=h)continue;
            for(int j=-l;j<=l;++j){
                int x=k%w+j;
                if((i==0&&j==0)||x<0||x>=w||b[y*w+x]<0)continue;
                const long long duration=static_cast<long long>(a[k])+std::abs(i)+std::abs(j)+b[y*w+x];
                if(a[e]-duration>=saving)++ans;
            }
        }
    }
    std::cout<<ans<<'\n';
}
