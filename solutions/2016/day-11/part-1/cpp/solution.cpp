// 2016 Day 11 Part 1: Radioisotope Thermoelectric Generators
// Original story: https://adventofcode.com/2016/day/11
// Problem: Move all generators and chips to top floor safely.
// Approach: BFS or A* on canonical sorted generator/chip floor pairs and elevator position; reject unsafe states.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

constexpr int PART = 1;
using Pair = std::array<int,2>;
using Pairs = std::vector<Pair>;

bool safe(const Pairs& pairs) {
    std::array<bool,4> generator{};
    for (auto p : pairs) generator[p[0]]=true;
    for (auto p : pairs) if (p[0]!=p[1] && generator[p[1]]) return false;
    return true;
}

std::string key(int floor, const Pairs& pairs) {
    std::string s(1,char('0'+floor));
    for (auto p : pairs) { s.push_back(char('0'+p[0])); s.push_back(char('0'+p[1])); }
    return s;
}

int minimum(Pairs start) {
    struct State { int floor; Pairs pairs; int dist; };
    std::sort(start.begin(),start.end());
    std::unordered_set<std::string> seen{key(0,start)};
    std::queue<State> queue;
    queue.push({0,std::move(start),0});
    while (!queue.empty()) {
        State cur=std::move(queue.front());
        queue.pop();
        bool finished=true;
        for (auto p:cur.pairs) if (p[0]!=3 || p[1]!=3) finished=false;
        if (finished) return cur.dist;
        std::vector<std::pair<std::size_t,int>> items;
        for (std::size_t i=0;i<cur.pairs.size();++i)
            for (int j=0;j<2;++j) if (cur.pairs[i][j]==cur.floor) items.emplace_back(i,j);
        for (int to : {cur.floor-1,cur.floor+1}) {
            if (to<0 || to>3) continue;
            for (std::size_t i=0;i<items.size();++i) {
                // j == i encodes carrying a single item; otherwise take both items.
                for (std::size_t j=i;j<items.size();++j) {
                    Pairs next=cur.pairs;
                    next[items[i].first][items[i].second]=to;
                    next[items[j].first][items[j].second]=to;
                    if (!safe(next)) continue;
                    std::sort(next.begin(),next.end());
                    if (seen.insert(key(to,next)).second) queue.push({to,std::move(next),cur.dist+1});
                }
            }
        }
    }
    throw std::runtime_error("No sequence of safe elevator moves exists");
}

int main(int argc,char** argv) {
    int extra=PART==1?0:2;
    if (argc!=1) {
        if (argc!=3 || std::string(argv[1])!="--extra-pairs") throw std::runtime_error("Use --extra-pairs N");
        extra=std::stoi(argv[2]); if (extra<0) throw std::runtime_error("Negative pair count");
    }
    std::ifstream in("input.txt");
    if (!in) throw std::runtime_error("Cannot open input.txt");
    std::map<std::string,Pair> elements;
    const std::regex item(R"(([a-z]+)( generator|-compatible microchip))");
    int floor=0;
    for (std::string line;std::getline(in,line);) {
        if (line.find_first_not_of(" \t\r")==std::string::npos) continue;
        if (floor>=4) throw std::runtime_error("Expected four floor descriptions");
        for (auto i=std::sregex_iterator(line.begin(),line.end(),item);i!=std::sregex_iterator();++i) {
            std::string name=(*i)[1];
            auto& pair=elements.try_emplace(name,Pair{-1,-1}).first->second;
            int pos=((*i)[2]==" generator")?0:1;
            if (pair[pos]>=0) throw std::runtime_error("Repeated item");
            pair[pos]=floor;
        }
        ++floor;
    }
    if (floor!=4) throw std::runtime_error("Expected four floor descriptions");
    Pairs pairs(extra,Pair{0,0});
    for (const auto& entry:elements) {
        auto p=entry.second;
        if (p[0]<0 || p[1]<0) throw std::runtime_error("Incomplete pair");
        pairs.push_back(p);
    }
    if (!safe(pairs)) throw std::runtime_error("Unsafe starting state");
    std::cout<<minimum(std::move(pairs))<<'\n';
}
