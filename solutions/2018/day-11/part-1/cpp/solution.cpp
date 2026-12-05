// 2018 Day 11 Part 1: Chronal Charge
// Original story: https://adventofcode.com/2018/day/11
// Problem: Find 3x3 square with greatest power.
// Approach: Compute cell power and summed-area table, scan squares.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
int main(){
    constexpr int part=1, n=300;
    std::ifstream f("input.txt");
    long long serial;
    if(!(f>>serial)) throw std::runtime_error("invalid grid serial");
    std::vector<std::vector<int>> sat(n+1,std::vector<int>(n+1));
    for(int y=1;y<=n;++y){
        int row=0;
        for(int x=1;x<=n;++x){
            const long long rack=x+10, p=(rack*y+serial)*rack;
            auto h=p/100-(p%100<0);
            row+=int((h%10+10)%10)-5;
            sat[y][x]=sat[y-1][x]+row;
        }
    }
    int best=std::numeric_limits<int>::min(), bx=0,by=0,bs=0;
    for(int s=part==1?3:1;s<=(part==1?3:n);++s)
        for(int y=0;y+s<=n;++y)
            for(int x=0;x+s<=n;++x) {
                int v=sat[y+s][x+s]-sat[y+s][x]-sat[y][x+s]+sat[y][x];
                if(v>best) {best=v; bx=x+1; by=y+1; bs=s;}
            }
    std::cout<<bx<<','<<by;
    if(part==2) std::cout<<','<<bs;
    std::cout<<'\n';
}
