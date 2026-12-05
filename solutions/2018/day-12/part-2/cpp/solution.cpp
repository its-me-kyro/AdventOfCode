// 2018 Day 12 Part 2: Subterranean Sustainability
// Original story: https://adventofcode.com/2018/day/12
// Problem: Evaluate 50 billion generations.
// Approach: Detect normalized shape repetition and extrapolate displacement and score.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
int main(int argc,char**argv){
    constexpr int part=2;
    long long target=part==1?20LL:50000000000LL,t=0;
    if(argc==3&&std::string(argv[1])=="--generations") target=std::stoll(argv[2]);
    if(target<0) throw std::runtime_error("negative generation");
    std::ifstream in("input.txt");
    std::string row;
    if(!std::getline(in,row)||row.rfind("initial state: ",0)!=0)
        throw std::runtime_error("invalid initial state");
    std::set<long long> plants;
    for(std::size_t i=15;i<row.size();++i) if(row[i]=='#') plants.insert(i-15);
    std::set<std::string> rules;
    while(std::getline(in,row)){
        if(!row.empty()&&row.back()=='\r') row.pop_back();
        if(row.size()==10&&row.substr(5)==" => #") rules.insert(row.substr(0,5));
    }
    if(rules.count(".....")) throw std::runtime_error("infinite plant population");
    std::map<std::vector<long long>,std::pair<long long,long long>> seen;
    while(!plants.empty()&&t<target){
        long long left=*plants.begin();
        std::vector<long long> shape;
        for(auto x:plants) shape.push_back(x-left);
        auto [i,inserted]=seen.emplace(shape,std::make_pair(t,left));
        if(!inserted){
            const auto [before, origin]=i->second;
            const auto period=t-before, cycles=(target-t)/period;
            if(cycles){
                std::set<long long> moved;
                for(auto x:plants) moved.insert(x+cycles*(left-origin));
                plants.swap(moved);
                t+=cycles*period;
                continue;
            }
        }
        std::set<long long> candidates, next;
        for(auto x:plants) for(int d=-2;d<=2;++d) candidates.insert(x+d);
        for(auto x:candidates){
            std::string key;
            for(int d=-2;d<=2;++d) key+=plants.count(x+d)?'#':'.';
            if(rules.count(key)) next.insert(x);
        }
        plants.swap(next);
        ++t;
    }
    long long sum=0;
    for(auto x:plants) sum+=x;
    std::cout<<sum<<'\n';
}
