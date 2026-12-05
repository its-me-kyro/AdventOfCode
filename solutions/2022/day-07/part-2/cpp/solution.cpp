// 2022 Day 7 Part 2: No Space Left On Device
// Original story: https://adventofcode.com/2022/day/7
// Problem: Find smallest directory freeing enough space.
// Approach: Compute required deletion from capacity and current usage, minimize qualifying size.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=2;
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using Path=std::vector<std::string>;
using Count=unsigned long long;
void add(Count& target,Count value){
    if(value>std::numeric_limits<Count>::max()-target) throw std::range_error("Size exceeds 64 bits");
    target+=value;
}
int main(){
    std::ifstream in("input.txt");if(!in) throw std::runtime_error("Missing input.txt");
    std::map<Path,Count> dirs{{{},0}},files;Path here;std::string line;
    auto child=[&](const std::string& n){
        if(n.empty()||n=="."||n==".."||n.find('/')!=std::string::npos) throw std::runtime_error("Invalid path name");
        auto p=here;p.push_back(n);return p;
    };
    while(std::getline(in,line)){
        if(!line.empty()&&line.back()=='\r') line.pop_back();
        if(line.empty()||line=="$ ls") continue;
        if(line.compare(0,5,"$ cd ")==0){
            auto n=line.substr(5);
            if(n=="/") here.clear();
            else if(n==".."){if(!here.empty()) here.pop_back();}
            else here=child(n);
            if(files.count(here)) throw std::runtime_error("File used as directory");
            dirs.emplace(here,0);
        }else if(line.compare(0,4,"dir ")==0){
            auto p=child(line.substr(4));
            if(files.count(p)) throw std::runtime_error("Conflicting listing");
            dirs.emplace(p,0);
        }else{
            const auto gap=line.find(' ');auto digits=line.substr(0,gap);
            if(gap==std::string::npos||digits.empty()||digits.find_first_not_of("0123456789")!=std::string::npos)
                throw std::runtime_error("Invalid directory listing");
            const auto size=std::stoull(digits);
            auto p=child(line.substr(gap+1));
            auto found=files.find(p);
            if(dirs.count(p)||(found!=files.end()&&found->second!=size)) throw std::runtime_error("Conflicting listing");
            files.emplace(p,size);
        }
    }
    for(const auto &entry:files){
        Path prefix;for(const auto& name:entry.first){add(dirs.at(prefix),entry.second);prefix.push_back(name);}
    }
    const auto total=dirs.at({});Count answer=0;
    if(PART==1){for(const auto &entry:dirs) if(entry.second<=100000) add(answer,entry.second);}
    else if(total>40000000){
        const auto need=total-40000000;answer=total;
        for(const auto &entry:dirs) if(entry.second>=need&&entry.second<answer) answer=entry.second;
    }
    std::cout<<answer<<'\n';
}
