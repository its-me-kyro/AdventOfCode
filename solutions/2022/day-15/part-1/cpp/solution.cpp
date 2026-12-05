// 2022 Day 15 Part 1: Beacon Exclusion Zone
// Original story: https://adventofcode.com/2022/day/15
// Problem: Count covered positions on target row excluding known beacons.
// Approach: Intersect each Manhattan diamond with row, merge intervals and subtract known beacon positions.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using ll=long long;
struct Sensor { ll x,y,r,bx,by; };
int main(int argc,char** argv) {
    ll row=2000000, limit=4000000;
    for(int i=1;i+1<argc;i+=2) {
        std::string arg=argv[i];
        if(arg=="--row") row=std::stoll(argv[i+1]);
        if(arg=="--limit") limit=std::stoll(argv[i+1]);
    }
    std::ifstream in("input.txt");
    const std::regex integer("-?[0-9]+");
    std::vector<Sensor> sensors;
    for(std::string line;std::getline(in,line);) {
        std::vector<ll> n;
        for(std::sregex_iterator i(line.begin(),line.end(),integer),e;i!=e;++i)
            n.push_back(std::stoll(i->str()));
        if(n.empty()) continue;
        if(n.size()!=4) throw std::runtime_error("invalid sensor");
        sensors.push_back({n[0],n[1],std::llabs(n[0]-n[2])+std::llabs(n[1]-n[3]),n[2],n[3]});
    }
    auto intervals=[&](ll y){
        std::vector<std::pair<ll,ll>> ranges;
        for(const auto& s:sensors) {
            ll h=s.r-std::llabs(s.y-y);
            if(h>=0) ranges.emplace_back(s.x-h,s.x+h);
        }
        std::sort(ranges.begin(),ranges.end());
        return ranges;
    };
    if(1==1) {
        std::vector<std::pair<ll,ll>> merged;
        for(auto [l,r]:intervals(row))
            if(!merged.empty() && l<=merged.back().second+1)
                merged.back().second=std::max(r,merged.back().second);
            else merged.emplace_back(l,r);
        ll total=0;
        for(auto [l,r]:merged) total+=r-l+1;
        std::set<ll> beacons;
        for(const auto& s:sensors) if(s.by==row) beacons.insert(s.bx);
        for(ll b:beacons)
            for(auto [l,r]:merged) if(l<=b && b<=r) { --total; break; }
        std::cout<<total<<'\n';
    } else {
        for(ll y=0;y<=limit;) {
            ll end=-1, slack=limit;
            for(auto [l,r]:intervals(y)) {
                if(r<0 || r<=end) continue;
                if(end==-1) {
                    if(l>0) break;
                    slack=std::min(slack,-l);
                } else {
                    if(l>end+1) break;
                    slack=std::min(slack,(end+1-l)/2);
                }
                end=r;
                if(end>=limit) break;
            }
            if(end+1<=limit) { std::cout<<(end+1)*4000000+y<<'\n'; return 0; }
            // Endpoints move by at most one cell per row.
            y+=std::min(slack,end-limit)+1;
        }
        throw std::runtime_error("no uncovered point");
    }
}
