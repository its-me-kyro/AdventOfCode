// 2024 Day 21 Part 1: Keypad Conundrum
// Original story: https://adventofcode.com/2024/day/21
// Problem: Find complexity of codes through nested robot keypads.
// Approach: Enumerate shortest valid keypad paths avoiding gaps, recursively compute cost on next directional keypad.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using Num=unsigned long long;
using Cost=std::map<std::string,Num>;
const std::string controls="^v<>A";
Num add(Num a,Num b){
    if(a>std::numeric_limits<Num>::max()-b)throw std::overflow_error("keypad cost too large");
    return a+b;
}
Cost table(const std::vector<std::string>& rows,const Cost& lower){
    std::vector<std::pair<int,int>> cells;
    std::map<std::pair<int,int>,int> positions;
    std::string keys;
    for(int r=0;r<static_cast<int>(rows.size());++r)
        for(int c=0;c<static_cast<int>(rows[r].size());++c)if(rows[r][c]!=' '){
            positions[{r,c}]=static_cast<int>(cells.size());cells.push_back({r,c});keys+=rows[r][c];
        }
    int n=static_cast<int>(cells.size()), states=5*n;
    const int dr[]={-1,1,0,0},dc[]={0,0,-1,1};
    Cost result;
    for(int from=0;from<n;++from){
        std::vector<Num> dist(states);
        std::vector<bool> known(states,false),used(states,false);
        known[from*5+4]=true;
        for(;;){
            int at=-1;
            for(int k=0;k<states;++k)if(known[k]&&!used[k]&&(at<0||dist[k]<dist[at]))at=k;
            if(at<0)break;
            used[at]=true;auto [r,c]=cells[at/5];
            for(int m=0;m<4;++m){
                auto p=positions.find({r+dr[m],c+dc[m]});
                if(p==positions.end())continue;
                int j=p->second*5+m;
                Num v=add(dist[at],lower.at({controls[at%5],controls[m]}));
                if(!known[j]||v<dist[j]){known[j]=true;dist[j]=v;}
            }
        }
        for(int to=0;to<n;++to){
            Num best=std::numeric_limits<Num>::max();
            for(int k=0;k<5;++k)if(known[to*5+k]){
                Num v=add(dist[to*5+k],lower.at({controls[k],'A'}));
                if(v<best)best=v;
            }
            result[{keys[from],keys[to]}]=best;
        }
    }
    return result;
}
int main(int argc,char** argv){
    constexpr int part=1;
    int layers=part==1?2:25;
    if(argc==3&&std::string(argv[1])=="--layers")layers=std::stoi(argv[2]);
    if(layers<0)throw std::invalid_argument("negative layer count");
    Cost cost;
    for(char a:controls)for(char b:controls)cost[{a,b}]=1;
    for(int k=0;k<layers;++k)cost=table({" ^A","<v>"},cost);
    cost=table({"789","456","123"," 0A"},cost);
    std::ifstream in("input.txt");
    std::string code;
    Num total=0;
    while(in>>code){
        if(code.size()<2||code.back()!='A'||code.find_first_not_of("0123456789")!=code.size()-1)
            throw std::invalid_argument("expected digits followed by A");
        char prev='A'; Num count=0;
        for(char c:code){count=add(count,cost.at({prev,c}));prev=c;}
        Num factor=std::stoull(code.substr(0,code.size()-1));
        if(factor&&count>std::numeric_limits<Num>::max()/factor)throw std::overflow_error("complexity too large");
        total=add(total,count*factor);
    }
    std::cout<<total<<'\n';
}
