// 2022 Day 5 Part 2: Supply Stacks
// Original story: https://adventofcode.com/2022/day/5
// Problem: Move groups without reversing order.
// Approach: Slice top block and extend destination with original order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=2;
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
int main(){
    std::ifstream in("input.txt"); if(!in) throw std::runtime_error("Missing input.txt");
    std::vector<std::string> rows; std::string line;
    while(std::getline(in,line) && line.find_first_not_of(" \t\r")!=std::string::npos) rows.push_back(line);
    if(rows.empty()) throw std::runtime_error("Missing stack labels");
    const std::regex number(R"(\d+)"),crate(R"(\[([A-Z])\])"),move(R"(\s*move (\d+) from (\d+) to (\d+)\s*)");
    using Id=unsigned long long;
    std::vector<Id> ids; std::vector<long long> center; std::map<Id,std::string> stacks;
    for(auto it=std::sregex_iterator(rows.back().begin(),rows.back().end(),number);it!=std::sregex_iterator();++it){
        const Id id=std::stoull(it->str());
        if(!id||!stacks.emplace(id,"").second) throw std::runtime_error("Invalid stack labels");
        ids.push_back(id);center.push_back(2*it->position()+it->length()-1);
    }
    if(ids.empty()) throw std::runtime_error("Missing stack labels");
    rows.pop_back();
    for(auto row=rows.rbegin();row!=rows.rend();++row){
        std::set<Id> used;
        for(auto it=std::sregex_iterator(row->begin(),row->end(),crate);it!=std::sregex_iterator();++it){
            const auto pos=2*(it->position()+1);
            auto distance=std::numeric_limits<long long>::max();std::size_t idx=0;bool tie=false;
            for(std::size_t i=0;i<center.size();++i){
                const auto x=std::llabs(pos-center[i]);
                if(x<distance){distance=x;idx=i;tie=false;} else if(x==distance) tie=true;
            }
            if(tie||distance>2||!used.insert(ids[idx]).second) throw std::runtime_error("Unaligned crate");
            stacks.at(ids[idx]).push_back(it->str(1)[0]);
        }
    }
    std::smatch m;
    while(std::getline(in,line)){
        if(line.find_first_not_of(" \t\r")==std::string::npos) continue;
        if(!std::regex_match(line,m,move)) throw std::runtime_error("Invalid move");
        const auto n=std::stoull(m[1]), src=std::stoull(m[2]), dst=std::stoull(m[3]);
        auto &a=stacks.at(src),&b=stacks.at(dst);
        if(n>a.size()) throw std::runtime_error("Move exceeds stack");
        if(!n||src==dst) continue;
        auto batch=a.substr(a.size()-n);a.erase(a.size()-n);
        if(PART==1) std::reverse(batch.begin(),batch.end());
        b+=batch;
    }
    for(auto id:ids) if(!stacks.at(id).empty()) std::cout<<stacks.at(id).back();
    std::cout<<'\n';
}
