// 2023 Day 14 Part 2: Parabolic Reflector Dish
// Original story: https://adventofcode.com/2023/day/14
// Problem: Find load after billion spin cycles.
// Approach: Simulate N/W/S/E tilts, detect repeated grid and skip periods.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main(){
    constexpr int part=2;
    std::ifstream in("input.txt");std::string row;std::vector<std::string> g;
    while(std::getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();g.push_back(row);}
    const int h=g.size(),w=g.at(0).size();
    auto tilt=[&](bool vertical,bool rev){
        const int lines=vertical?w:h,span=vertical?h:w,step=rev?-1:1,first=rev?span-1:0;
        for(int line=0;line<lines;++line){
            int store=first;
            for(int pos=first;pos>=0&&pos<span;pos+=step){
                char& cell=g[vertical?pos:line][vertical?line:pos];
                if(cell=='#')store=pos+step;
                else if(cell=='O'){
                    if(pos!=store){cell='.';g[vertical?store:line][vertical?line:store]='O';}
                    store+=step;
                }
            }
        }
    };
    if(part==1)tilt(true,false);
    else{
        static constexpr long long limit=1000000000LL;
        std::unordered_map<std::string,long long> seen;
        for(long long i=0;i<limit;){
            std::string key; for(const auto& l:g) key+=l;
            auto [it,new_state]=seen.emplace(std::move(key),i);
            if(!new_state){
                long long period=i-it->second,skip=(limit-i)/period;
                if(skip){i+=skip*period;continue;}
            }
            tilt(true,false);tilt(false,false);tilt(true,true);tilt(false,true);++i;
        }
    }
    long long result=0;
    for(int y=0;y<h;++y)for(char c:g[y])if(c=='O')result+=h-y;
    std::cout<<result<<'\n';
}
