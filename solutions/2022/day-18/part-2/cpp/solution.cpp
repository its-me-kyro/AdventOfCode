// 2022 Day 18 Part 2: Boiling Boulders
// Original story: https://adventofcode.com/2022/day/18
// Problem: Count only exterior surface.
// Approach: Flood-fill air in padded bounding box and count faces adjacent to reachable air.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <queue>
#include <set>
using P=std::array<long long,3>;
int main(){
    std::set<P> cubes;
    std::ifstream in("input.txt");
    P p; char a,b;
    while(in>>p[0]>>a>>p[1]>>b>>p[2]) cubes.insert(p);
    long long area=0;
    if(!cubes.empty()) {
        auto adjacent=[](P x){
            std::array<P,6> v;
            for(int i=0;i<6;i++){v[i]=x;v[i][i/2]+=(i%2?1:-1);}
            return v;
        };
        if(2==1) {
            for(auto x:cubes) for(auto y:adjacent(x)) area+=!cubes.count(y);
        } else {
            P lo=*cubes.begin(), hi=lo;
            for(auto x:cubes) for(int j=0;j<3;j++){
                lo[j]=std::min(lo[j],x[j]);hi[j]=std::max(hi[j],x[j]);
            }
            for(int j=0;j<3;j++){--lo[j];++hi[j];}
            std::queue<P> q; q.push(lo);
            std::set<P> seen{lo};
            while(!q.empty()){
                auto x=q.front();q.pop();
                for(auto y:adjacent(x)){
                    if(cubes.count(y)){++area;continue;}
                    bool inside=true;
                    for(int j=0;j<3;j++) if(y[j]<lo[j]||y[j]>hi[j]) inside=false;
                    if(inside&&seen.insert(y).second) q.push(y);
                }
            }
        }
    }
    std::cout<<area<<'\n';
}
