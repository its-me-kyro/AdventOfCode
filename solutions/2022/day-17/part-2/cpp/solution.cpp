// 2022 Day 17 Part 2: Pyroclastic Flow
// Original story: https://adventofcode.com/2022/day/17
// Problem: Find height after trillion rocks.
// Approach: Detect cycle of shape index, jet index and canonical reachable top contour; skip repeated periods.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using ll=long long;
struct Snapshot { ll rock, height; std::size_t index; };
int main(int argc,char** argv) {
    ll target=2==1?2022LL:1000000000000LL;
    if(argc==3 && std::string(argv[1])=="--rocks") target=std::stoll(argv[2]);
    std::ifstream in("input.txt");std::string jets;in>>jets;
    if(jets.empty()||jets.find_first_not_of("<>")!=std::string::npos) throw std::runtime_error("invalid jet pattern");
    const std::vector<std::vector<std::pair<int,int>>> shapes={
        {{0,0},{1,0},{2,0},{3,0}},{{1,0},{0,1},{1,1},{2,1},{1,2}},
        {{0,0},{1,0},{2,0},{2,1},{2,2}},{{0,0},{0,1},{0,2},{0,3}},{{0,0},{1,0},{0,1},{1,1}}
    };
    std::unordered_map<std::string,Snapshot> seen;
    std::vector<unsigned char> rows{127};
    std::vector<ll> minima;
    std::size_t jet=0;
    ll top=0,rock=0,extra=0,window=48;
    bool skipped=false;
    while(rock<target) {
        if(!skipped&&top>=window) {
            auto key=std::to_string(rock%5)+":"+std::to_string(jet)+":";
            for(ll h=top-window+1;h<=top;++h)key.push_back(static_cast<char>(rows[h]));
            auto it=seen.find(key);
            if(it!=seen.end()) {
                auto [old,height,index]=it->second;
                ll low=*std::min_element(minima.begin()+index,minima.end());
                // All queries must stay in the repeated top slice.
                if(low>height-window) {
                    ll period=rock-old, count=(target-rock)/period;
                    if(count) {
                        extra+=count*(top-height);
                        rock+=count*period;
                        skipped=true;
                        if(rock==target) break;
                    }
                } else {
                    window=std::max(2*window,height-low+1);
                    seen.clear();
                }
            }
            if(!skipped) seen[key]={rock,top,minima.size()};
        }
        const auto& shape=shapes[rock%5];
        int x=2; ll y=top+4,low=y;
        auto fits=[&](int a,ll b){
            low=std::min(low,b);
            for(auto [dx,dy]:shape) {
                auto yy=b+dy;
                int xx=a+dx;
                if(xx<0||xx>=7||yy<=0) return false;
                if(yy<static_cast<ll>(rows.size())&&(rows[yy]&(1<<xx)))return false;
            }
            return true;
        };
        for(;;) {
            int dx=jets[jet]=='>'?1:-1;
            jet=(jet+1)%jets.size();
            if(fits(x+dx,y))x+=dx;
            if(fits(x,y-1))--y;else break;
        }
        for(auto [dx,dy]:shape) {
            ll h=y+dy;
            if(h>=static_cast<ll>(rows.size())) rows.resize(static_cast<std::size_t>(h)+1);
            rows[h]|=1<<(x+dx);
            top=std::max(top,h);
        }
        minima.push_back(low);
        ++rock;
    }
    std::cout<<top+extra<<'\n';
}
