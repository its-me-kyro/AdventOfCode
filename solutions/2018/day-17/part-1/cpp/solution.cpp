// 2018 Day 17 Part 1: Reservoir Research
// Original story: https://adventofcode.com/2018/day/17
// Problem: Count water reached within clay y-range.
// Approach: Flow downward until blocked, spread sideways; fill rows only if bounded, recurse on spills.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
struct Frame {int x,y,stage=0,l=x,r=x;bool wall=false;};
int main(){
    std::ifstream in("input.txt");std::string line;std::regex vein(R"(([xy])=(\d+), [xy]=(\d+)\.\.(\d+))");
    std::set<std::pair<int,int>> clay,flow,settled;
    int lo=std::numeric_limits<int>::max(),hi=-1;
    while(std::getline(in,line)){
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty())continue;
        std::smatch m;if(!std::regex_match(line,m,vein))throw std::runtime_error("Invalid clay line");
        int f=std::stoi(m[2]),a=std::stoi(m[3]),b=std::stoi(m[4]);bool vertical=m[1]=="x";
        for(int i=a;i<=b;++i){int x=vertical?f:i,y=vertical?i:f;clay.emplace(x,y);lo=std::min(lo,y);hi=std::max(hi,y);}
    }
    std::vector<Frame> stack={{500,0}};
    bool support=false;
    while(!stack.empty()){
        auto &f=stack.back();int x=f.x,y=f.y,s=f.stage,l=f.l,r=f.r;bool wall=f.wall;
        if(s==0){
            if(clay.count({x,y})||settled.count({x,y})){stack.pop_back();support=true;}
            else if(y>hi||flow.count({x,y})){stack.pop_back();support=false;}
            else{flow.emplace(x,y);f.stage=1;stack.push_back({x,y+1});}
        }else if(s==1){
            if(!support)stack.pop_back();else f.stage=2;
        }else if(s==2){
            if(clay.count({l-1,y})){f.wall=true;f.stage=4;}
            else{--f.l;f.stage=3;flow.emplace(l-1,y);stack.push_back({l-1,y+1});}
        }else if(s==3)f.stage=support?2:4;
        else if(s==4){
            if(clay.count({r+1,y})){
                if(wall)for(int u=l;u<=r;++u)settled.emplace(u,y);
                stack.pop_back();support=wall;
            }else{++f.r;f.stage=5;flow.emplace(r+1,y);stack.push_back({r+1,y+1});}
        }else if(support)f.stage=4;else stack.pop_back();
    }
    int total=0;for(const auto&p:(PART==1?flow:settled))total+=lo<=p.second&&p.second<=hi;
    std::cout<<total<<'\n';
}
