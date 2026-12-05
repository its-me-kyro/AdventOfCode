// 2016 Day 13 Part 1: A Maze of Twisty Little Cubicles
// Original story: https://adventofcode.com/2016/day/13
// Problem: Find shortest path to target in formula-generated maze.
// Approach: Use BFS over nonnegative coordinates; determine open cells by parity of formula bit count.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>

constexpr int PART = 1;
int main(int argc,char** argv) {
    using Position=std::pair<int,int>;
    Position target{31,39};
    int steps=50;
    for(int i=1;i<argc;++i) {
        std::string arg=argv[i];
        if (arg=="--target" && i+2<argc) { target.first=std::stoi(argv[++i]); target.second=std::stoi(argv[++i]); }
        else if (arg=="--steps" && i+1<argc) steps=std::stoi(argv[++i]);
        else throw std::runtime_error("Use --target X Y or --steps N");
    }
    long long favorite;
    std::ifstream in("input.txt");
    if (!(in>>favorite) || favorite<0 || target.first<0 || target.second<0 || steps<0)
        throw std::runtime_error("Expected nonnegative favorite number, target and step limit");
    auto open_at=[favorite](int x,int y) {
        const unsigned long long a=x,b=y;
        auto n=a*a+3*a+2*a*b+b+b*b+static_cast<unsigned long long>(favorite);
        int parity=0;
        while (n) { parity^=1; n&=n-1; }
        return parity==0;
    };
    if (!open_at(1,1) || (PART==1 && !open_at(target.first,target.second)))
        throw std::runtime_error("Start or requested target is a wall");
    std::set<Position> seen{{1,1}};
    std::queue<std::pair<Position,int>> queue;
    queue.push({{1,1},0});
    while (!queue.empty()) {
        auto [pos,dist]=queue.front(); queue.pop();
        if (PART==1 && pos==target) { std::cout<<dist<<'\n'; return 0; }
        if (PART==2 && dist==steps) continue;
        auto [x,y]=pos;
        for (Position next : {Position{x-1,y},Position{x+1,y},Position{x,y-1},Position{x,y+1}}) {
            auto [nx,ny]=next;
            if (nx>=0 && ny>=0 && open_at(nx,ny) && seen.insert(next).second) queue.push({next,dist+1});
        }
    }
    if (PART==1) throw std::runtime_error("Target is unreachable");
    std::cout<<seen.size()<<'\n';
}
