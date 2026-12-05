// 2015 Day 21 Part 1: RPG Simulator 20XX
// Original story: https://adventofcode.com/2015/day/21
// Problem: Find cheapest equipment set defeating boss.
// Approach: Enumerate legal gear and compare turns to kill using max(1, attack-defense).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
struct Item { int cost, damage, armor; };
Item operator+(Item a,Item b) {
    return {a.cost+b.cost,a.damage+b.damage,a.armor+b.armor};
}
int main() {
    std::ifstream in("input.txt"); std::string line;
    std::map<std::string,int> boss;
    while (std::getline(in,line)) {
        const auto colon=line.find(':');
        if (colon!=std::string::npos) boss.emplace(line.substr(0,colon),std::stoi(line.substr(colon+1)));
    }
    const std::array<Item,5> weapons={Item{8,4,0},{10,5,0},{25,6,0},{40,7,0},{74,8,0}};
    const std::array<Item,6> armor={Item{0,0,0},{13,0,1},{31,0,2},{53,0,3},{75,0,4},{102,0,5}};
    const std::array<Item,6> rings={Item{25,1,0},{50,2,0},{100,3,0},{20,0,1},{40,0,2},{80,0,3}};
    std::vector<Item> choices{{0,0,0}};
    for (std::size_t i=0;i<rings.size();++i) {
        choices.push_back(rings[i]);
        for(std::size_t j=i+1;j<rings.size();++j) choices.push_back(rings[i]+rings[j]);
    }
    bool found=false; int best=1==1 ? std::numeric_limits<int>::max() : 0;
    for (auto w:weapons) for(auto a:armor) for(auto r:choices) {
        const auto item=w+a+r;
        const int hit=std::max(1,item.damage-boss.at("Armor"));
        const int took=std::max(1,boss.at("Damage")-item.armor);
        const int kill=(boss.at("Hit Points")+hit-1)/hit;
        const int lose=(100+took-1)/took;
        if ((kill<=lose)==(1==1)) {
            found=true;
            best=1==1 ? std::min(best,item.cost) : std::max(best,item.cost);
        }
    }
    if (!found) throw std::runtime_error("No loadout meets the requested outcome");
    std::cout<<best<<'\n';
}
