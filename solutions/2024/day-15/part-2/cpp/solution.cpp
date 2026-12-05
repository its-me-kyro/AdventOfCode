// 2024 Day 15 Part 2: Warehouse Woes
// Original story: https://adventofcode.com/2024/day/15
// Problem: Use two-cell-wide boxes.
// Approach: For each push discover all dependent boxes, reject wall collisions, move all simultaneously.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <stdexcept>
int main() {
    std::ifstream input("input.txt");
    std::string line,moves;
    std::vector<std::string> rows;
    while (std::getline(input,line)) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        if (line.empty()) break;
        rows.push_back(line);
    }
    while (std::getline(input,line)) moves+=line;
    const int stride=static_cast<int>(rows.at(0).size())*PART;
    std::unordered_set<int> wall,box;
    int robot=-1;
    for(int y=0;y<static_cast<int>(rows.size());++y)
      for(int x=0;x<static_cast<int>(rows[y].size());++x) {
        int p=y*stride+x*PART;
        if(rows[y][x]=='#') for(int i=0;i<PART;++i) wall.insert(p+i);
        if(rows[y][x]=='O') box.insert(p);
        if(rows[y][x]=='@') robot=p;
      }
    const auto owner=[&](int p) {
        for(int i=0;i<PART;++i) if(box.count(p-i)) return p-i;
        return -1;
    };
    for(char c:moves) {
        int delta=0;
        if(c=='<') delta=-1;
        else if(c=='>') delta=1;
        else if(c=='^') delta=-stride;
        else if(c=='v') delta=stride;
        else continue;
        const int target=robot+delta;
        if(wall.count(target)) continue;
        const int first=owner(target);
        if(first!=-1) {
            std::vector<int> queue{first};
            std::unordered_set<int> moving{first};
            bool blocked=false;
            for(std::size_t k=0;k<queue.size() && !blocked;++k) {
                const int anchor=queue[k];
                for(int i=0;i<PART;++i) {
                    const int spot=anchor+delta+i;
                    if(wall.count(spot)){blocked=true;break;}
                    const int other=owner(spot);
                    if(other!=-1 && moving.insert(other).second) queue.push_back(other);
                }
            }
            if(blocked) continue;
            for(int p:moving) box.erase(p);
            for(int p:moving) box.insert(p+delta);
        }
        robot=target;
    }
    long long answer=0;
    for(int p:box) answer+=100LL*(p/stride)+p%stride;
    std::cout<<answer<<'\n';
}
