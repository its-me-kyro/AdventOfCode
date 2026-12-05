// 2023 Day 19 Part 2: Aplenty
// Original story: https://adventofcode.com/2023/day/19
// Problem: Count all accepted x/m/a/s values from 1 to 4000.
// Approach: Recursively split hyperrectangles on thresholds, sum accepted volumes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using Item=std::array<long long,4>;
using Box=std::array<std::pair<long long,long long>,4>;
struct Rule{int field;char op; long long cut;std::string target;};
using Rules=std::map<std::string,std::vector<Rule>>;
const std::string FIELDS="xmas";
bool accepted(const Rules& ws,const Item& p){
    std::string state="in";
    std::set<std::string> seen;
    while(state!="A"&&state!="R"){
        if(!seen.insert(state).second)throw std::runtime_error("nonterminating item workflow");
        const auto& rules=ws.at(state);
        const auto it=std::find_if(rules.begin(),rules.end(),[&](const Rule& r){
            return r.field<0||(r.op=='<'?p[r.field]<r.cut:p[r.field]>r.cut);
        });
        if(it==rules.end())throw std::runtime_error("missing fallback");
        state=it->target;
    }
    return state=="A";
}
using Seen=std::set<std::pair<std::string,Box>>;
unsigned long long count(const Rules& ws,const std::string& state,Box b,Seen& active){
    if(state=="R")return 0;
    if(state=="A"){
        unsigned long long v=1;
        for(const auto& [a,z]:b)v*=z-a+1;
        return v;
    }
    const auto key=std::make_pair(state,b);
    if(!active.insert(key).second)throw std::runtime_error("nonterminating workflow box");
    unsigned long long total=0;
    bool finished=false;
    for(const auto& r:ws.at(state)){
        if(r.field<0){total+=count(ws,r.target,b,active);finished=true;break;}
        const auto [a,z]=b[r.field];
        // Handle all-or-none branches before computing cut ± 1.
        const bool all=r.op=='<'?z<r.cut:a>r.cut;
        const bool none=r.op=='<'?a>=r.cut:z<=r.cut;
        if(none)continue;
        if(all){total+=count(ws,r.target,b,active);finished=true;break;}
        auto hit=b;
        if(r.op=='<'){hit[r.field].second=r.cut-1;b[r.field].first=r.cut;}
        else{hit[r.field].first=r.cut+1;b[r.field].second=r.cut;}
        total+=count(ws,r.target,hit,active);
    }
    if(!finished)throw std::runtime_error("missing fallback");
    active.erase(key);return total;
}
int main(int argc,char** argv){
    std::ifstream in("input.txt");
    Rules ws;
    std::vector<Item> items;
    for(std::string line;std::getline(in,line);){
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty())continue;
        const auto bracket=line.find('{');
        if(bracket==std::string::npos||line.back()!='}')throw std::runtime_error("bad input line");
        std::istringstream body(line.substr(bracket+1,line.size()-bracket-2));
        if(bracket==0){
            Item p{};
            for(std::string key;std::getline(body,key,',');)
                p.at(FIELDS.find(key.at(0)))=std::stoll(key.substr(2));
            items.push_back(p);
        }else{
            auto& rules=ws[line.substr(0,bracket)];
            for(std::string r;std::getline(body,r,',');){
                auto colon=r.find(':');
                if(colon==std::string::npos)rules.push_back({-1,' ',0,r});
                else{
                    const auto field=FIELDS.find(r.at(0));
                    if(field==std::string::npos)throw std::runtime_error("unknown field");
                    rules.push_back({static_cast<int>(field),r.at(1),std::stoll(r.substr(2,colon-2)),r.substr(colon+1)});
                }
            }
        }
    }
    if(PART==1){
        unsigned long long total=0;
        for(const auto& p:items)if(accepted(ws,p))for(auto value:p)total+=value;
        std::cout<<total<<'\n';
    }else{
        const long long limit=argc==3&&std::string(argv[1])=="--limit"?std::stoll(argv[2]):4000;
        if(limit<1||limit>55000)throw std::runtime_error("limit must be 1..55000");
        Box b;b.fill({1,limit});Seen active;
        std::cout<<count(ws,"in",b,active)<<'\n';
    }
}
