// 2017 Day 13 Part 2: Packet Scanners
// Original story: https://adventofcode.com/2017/day/13
// Problem: Find smallest safe delay.
// Approach: Test delay against modular forbidden residues; accelerate with residue sieving if needed.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>
using U = unsigned long long;
using Layer = std::pair<U,U>;
using Rule = std::pair<U,std::unordered_set<U>>;
constexpr U u_max=std::numeric_limits<U>::max();

U period_for(U range){
    if(range<2 || range-1>u_max/2) throw std::runtime_error("scanner period out of range");
    return 2*(range-1);
}
bool lcm_fits(U a,U b,U limit,U& value){
    a/=std::gcd(a,b);
    if(a>limit/b)return false;
    value=a*b;
    return true;
}
void print_delay(const std::vector<Layer>& layers) {
    std::map<U,std::unordered_set<U>> table;
    for(const auto& [depth,range]:layers){
        if(range==1){std::cout<<"-1\n";return;}
        const auto period=period_for(range);
        table[period].insert((period-depth%period)%period);
    }
    U wheel=1;
    std::vector<U> residues{0};
    std::vector<Rule> other;
    for(const auto& [period,bad]:table) {
        if(bad.size()==period){std::cout<<"-1\n";return;}
        U step;
        if(!lcm_fits(wheel,period,1000000,step)){
            other.emplace_back(period,bad);
            continue;
        }
        std::vector<U> next;
        for(U base=0;base<step;base+=wheel) for(U r:residues)
            if(bad.count((base+r)%period)==0)next.push_back(base+r);
        if(next.empty()){std::cout<<"-1\n";return;}
        wheel=step;residues.swap(next);
    }
    U repeat=wheel;
    bool bounded=true;
    for(const auto& [period,bad]:other){
        U value;
        if(!lcm_fits(repeat,period,u_max,value)){bounded=false;break;}
        repeat=value;
    }
    for(U base=0;!bounded || base<repeat;){
        for(U r:residues) {
            if(r>u_max-base)break;
            const U d=base+r;
            bool good=true;
            for(const auto& [period,bad]:other)if(bad.count(d%period)){good=false;break;}
            if(good){std::cout<<d<<'\n';return;}
        }
        if(wheel>u_max-base)break;
        base+=wheel;
    }
    if(!bounded)throw std::runtime_error("delay search exceeded the 64-bit domain");
    std::cout<<"-1\n";
}
int main(){
    std::ifstream f("input.txt"); if(!f) return 1;
    std::vector<Layer> layers;
    std::string s;
    while(std::getline(f,s)){
        const auto colon=s.find(':'); if(colon==std::string::npos)continue;
        layers.emplace_back(std::stoull(s.substr(0,colon)),std::stoull(s.substr(colon+1)));
    }
    if(2==1){
        U result=0;
        for(const auto& [d,r]:layers)if(r==1 || d%period_for(r)==0){
            if(d>u_max/r || d*r>u_max-result)throw std::runtime_error("severity out of range");
            result+=d*r;
        }
        std::cout<<result<<'\n';
    } else print_delay(layers);
}
