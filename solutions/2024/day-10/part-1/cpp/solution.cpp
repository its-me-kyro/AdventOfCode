// 2024 Day 10 Part 1: Hoof It
// Original story: https://adventofcode.com/2024/day/10
// Problem: Sum distinct height-nine endpoints reachable from each zero.
// Approach: DP from height nine down, union reachable endpoint sets via +1 edges.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
struct Score { set<size_t> peaks; uint64_t ways=0; bool ready=false; };
int main(){
    constexpr int part=1;
    ifstream in("input.txt");
    vector<string> g;string row;
    while(getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();g.push_back(row);}
    if(g.empty()||g.front().empty())throw runtime_error("Missing map");
    const auto h=static_cast<int>(g.size()),w=static_cast<int>(g.front().size());
    for(const auto& s:g)if(s.size()!=g.front().size()||s.find_first_not_of("0123456789")!=string::npos)throw runtime_error("Invalid map");
    vector<Score> memo(static_cast<size_t>(h)*w);
    constexpr array<int,4> dx{0,1,0,-1},dy{1,0,-1,0};
    function<const Score&(int,int)> visit=[&](int x,int y)->const Score&{
        const size_t id=static_cast<size_t>(y)*w+x;auto& ret=memo[id];
        if(ret.ready)return ret;
        const char z=g[y][x];
        if(z=='9'){ret.peaks.insert(id);ret.ways=1;}
        else for(size_t d=0;d<4;d++){
            const int a=x+dx[d],b=y+dy[d];
            if(a<0||a>=w||b<0||b>=h||g[b][a]!=z+1)continue;
            const auto& next=visit(a,b);
            ret.peaks.insert(next.peaks.begin(),next.peaks.end());
            ret.ways+=next.ways;
        }
        ret.ready=true;return ret;
    };
    uint64_t sum=0;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(g[y][x]=='0'){
        const auto& score=visit(x,y);sum+=part==1?score.peaks.size():score.ways;
    }
    cout<<sum<<'\n';
}
