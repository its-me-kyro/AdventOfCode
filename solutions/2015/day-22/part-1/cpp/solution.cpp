// 2015 Day 22 Part 1: Wizard Simulator 20XX
// Original story: https://adventofcode.com/2015/day/22
// Problem: Find least mana winning a spell battle.
// Approach: Dijkstra over HP, mana, boss HP, effect timers and turn; apply effects and spell legality exactly.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>
using State=std::array<int,6>; // hp, mana, boss hp, shield, poison, recharge
struct Spell { int cost,hit,heal,slot,length; };
constexpr std::array<Spell,5> spells={Spell{53,4,0,-1,0},{73,2,2,-1,0},{113,0,0,3,6},{173,0,0,4,6},{229,0,0,5,5}};
State effects(State s) {
    if(s[4]) s[2]-=3;
    if(s[5]) s[1]+=101;
    for(int i=3;i<6;++i) if(s[i]) --s[i];
    return s;
}
int solve(State start, int damage) {
    using Entry=std::pair<int,State>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> q;
    std::map<State,int> best{{start,0}};
    q.push({0,start});
    while(!q.empty()) {
        auto [paid,s]=q.top();q.pop();
        if(best.at(s)!=paid) continue;
        if(s[2]<=0) return paid;
        if(1==2 && --s[0]<=0) continue;
        s=effects(s);
        if(s[2]<=0) return paid;
        for(const auto spell:spells) {
            if(s[1]<spell.cost || (spell.slot>=0 && s[spell.slot])) continue;
            auto next=s;
            next[0]+=spell.heal;
            next[1]-=spell.cost;
            next[2]-=spell.hit;
            if(spell.slot>=0) next[spell.slot]=spell.length;
            if(next[2]>0) {
                next=effects(next);
                if(next[2]>0) next[0]-=std::max(1,damage-(next[3]?7:0));
            }
            const int price=paid+spell.cost;
            const auto seen=best.find(next);
            if(next[0]>0 && (seen==best.end()||price<seen->second)) {
                best[next]=price;
                q.push({price,next});
            }
        }
    }
    return -1;
}
int main(int argc,char** argv) {
    const int player_hp=argc>1 ? std::stoi(argv[1]) : 50;
    const int player_mana=argc>2 ? std::stoi(argv[2]) : 500;
    std::ifstream in("input.txt"); std::string line;
    std::map<std::string,int> boss;
    while(std::getline(in,line)) {
        const auto colon=line.find(':');
        if(colon!=std::string::npos) boss.emplace(line.substr(0,colon),std::stoi(line.substr(colon+1)));
    }
    std::cout<<solve({player_hp,player_mana,boss.at("Hit Points"),0,0,0},boss.at("Damage"))<<'\n';
}
