// 2017 Day 25 Part 1: The Halting Problem
// Original story: https://adventofcode.com/2017/day/25
// Problem: Compute diagnostic checksum of Turing machine.
// Approach: Parse transition table; simulate sparse tape and count ones after specified steps.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

struct Rule{bool write=false;int move=0;size_t next=0;};
int main(){
    std::ifstream f("input.txt");
    const std::string text((std::istreambuf_iterator<char>(f)),std::istreambuf_iterator<char>());
    const std::regex begin(R"(Begin in state (\w+))"),count(R"(checksum after (\d+) steps?)"),state_re(R"(In state (\w+):)");
    const std::regex case_re(R"(current value is ([01])[^\w]+Write the value ([01])[^\w]+Move one slot to the (left|right)[^\w]+Continue with state (\w+))");
    std::smatch start,steps_match;
    if(!std::regex_search(text,start,begin)||!std::regex_search(text,steps_match,count))throw std::invalid_argument("invalid blueprint header");
    auto steps=std::stoll(steps_match[1].str());
    std::vector<std::array<Rule,2>> rules;
    std::map<std::string,size_t> ids;
    auto id=[&](const std::string& s){
        auto [it,inserted]=ids.emplace(s,ids.size());
        if(inserted)rules.emplace_back();
        return it->second;
    };
    auto state=id(start[1].str());
    for(std::sregex_iterator it(text.begin(),text.end(),state_re),end;it!=end;){
        size_t src=id((*it)[1].str());
        size_t first=it->position()+it->length();
        ++it;
        size_t last=it==end?text.size():static_cast<size_t>(it->position());
        auto block=text.substr(first,last-first);
        for(std::sregex_iterator row(block.begin(),block.end(),case_re);row!=end;++row){
            size_t next=id((*row)[4].str());
            size_t value=(*row)[1].str()=="1"?1:0;
            rules[src][value]=Rule{(*row)[2].str()=="1",(*row)[3].str()=="right"?1:-1,next};
        }
    }
    long long pos=0;
    std::unordered_set<long long> tape;
    for(long long i=0;i<steps;++i){
        const auto r=rules.at(state)[tape.count(pos)];
        if(r.move==0)throw std::invalid_argument("missing state branch");
        if(r.write)tape.insert(pos);else tape.erase(pos);
        pos+=r.move;state=r.next;
    }
    std::cout<<tape.size()<<'\n';
}
