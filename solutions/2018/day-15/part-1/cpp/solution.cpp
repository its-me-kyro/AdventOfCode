// 2018 Day 15 Part 1: Beverage Bandits
// Original story: https://adventofcode.com/2018/day/15
// Problem: Compute battle outcome.
// Approach: Simulate rounds in reading order; BFS move by distance and reading-order ties; attack lowest HP with ties.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;

#include <algorithm>
#include <fstream>
#include <iostream>
#include <optional>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

struct Unit { int p; char team; int hp=200; };
int main(){
    std::ifstream in("input.txt"); std::vector<std::string> rows; std::string line;
    while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back(); if(!line.empty())rows.push_back(line);}
    if(rows.empty())throw std::runtime_error("Empty arena");
    int w=static_cast<int>(rows[0].size()),h=static_cast<int>(rows.size());
    std::vector<char> floor(w*h);std::vector<Unit> initial;
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        char c=rows.at(y).at(x);int p=y*w+x;
        floor[p]=(c=='.'||c=='E'||c=='G');
        if(c=='E'||c=='G')initial.push_back({p,c,200});
    }
    auto adjacent=[&](int p){
        std::vector<int> result;
        if(p>=w)result.push_back(p-w);
        if(p%w)result.push_back(p-1);
        if(p%w<w-1)result.push_back(p+1);
        if(p+w<w*h)result.push_back(p+w);
        return result;
    };
    auto battle=[&](int power,bool protect)->std::optional<int>{
        auto units=initial;std::vector<int> held(w*h,-1);int left[2]{};
        auto team=[](char c){return c=='E'?0:1;};
        for(int i=0;i<static_cast<int>(units.size());++i){held[units[i].p]=i;++left[team(units[i].team)];}
        auto dist=[&](int start){
            std::vector<int> d(w*h,-1);std::queue<int> q; q.push(start);d[start]=0;
            while(!q.empty()){int p=q.front();q.pop();for(int n:adjacent(p))if(floor[n]&&held[n]<0&&d[n]<0){d[n]=d[p]+1;q.push(n);}}
            return d;
        };
        int rounds=0;std::set<std::vector<std::pair<int,int>>> seen;
        auto score=[&](){int hp=0;for(const auto&u:units)hp+=std::max(u.hp,0);return rounds*hp;};
        while(left[0]&&left[1]){
            std::vector<std::pair<int,int>> snapshot;for(const auto &u:units)snapshot.emplace_back(u.p,u.hp);
            if(!seen.insert(snapshot).second)return std::nullopt;
            std::vector<int> turn;for(int i:held)if(i>=0)turn.push_back(i);
            for(int i:turn){
                auto &u=units[i];if(u.hp<=0)continue;
                int enemy=1-team(u.team);if(!left[enemy])return score();
                auto targets=[&](int p){
                    std::vector<int> targets;for(int q:adjacent(p))if(held[q]>=0&&team(units[held[q]].team)==enemy)targets.push_back(held[q]);return targets;
                };
                auto near=targets(u.p);
                if(near.empty()){
                    held[u.p]=-1;const auto d=dist(u.p);
                    std::pair<int,int> best={w*h+1,-1};
                    for(int p=0;p<w*h;++p)if(d[p]>0&&!targets(p).empty())best=std::min(best,{d[p],p});
                    if(best.second>=0){
                        const auto back=dist(best.second);std::pair<int,int> step={w*h+1,-1};
                        for(int p:adjacent(u.p))if(back[p]>=0)step=std::min(step,{back[p],p});
                        u.p=step.second;
                    }
                    held[u.p]=i;near=targets(u.p);
                }
                if(!near.empty()){
                    int j=*std::min_element(near.begin(),near.end(),[&](int a,int b){return std::tie(units[a].hp,units[a].p)<std::tie(units[b].hp,units[b].p);});
                    auto &v=units[j];v.hp-=u.team=='E'?power:3;
                    if(v.hp<=0){held[v.p]=-1;--left[enemy];if(protect&&enemy==0)return std::nullopt;}
                }
            }
            ++rounds;
        }
        return score();
    };
    std::optional<int> answer;
    if(PART==1)answer=battle(3,false);
    else for(int power=3;power<=200&&!answer;++power)answer=battle(power,true);
    if(!answer)throw std::runtime_error("No terminating battle under the requested conditions");
    std::cout<<*answer<<'\n';
}
