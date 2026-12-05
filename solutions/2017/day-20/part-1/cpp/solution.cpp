// 2017 Day 20 Part 1: Particle Swarm
// Original story: https://adventofcode.com/2017/day/20
// Problem: Find particle staying closest in long run.
// Approach: Compare eventual Manhattan polynomial coefficients derived from acceleration, velocity and position.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

constexpr int PART = 1;
// Checked bounds keep discriminants within signed 64-bit integers.
using I = long long;
using Particle=std::array<I,9>;
using Times=std::optional<std::set<I>>;

I isqrt(I n) {
    I lo=0,hi=I(1)<<32;
    while(hi-lo>1){I m=(lo+hi)/2;if(m<=n/m)lo=m;else hi=m;}
    return lo;
}
Times times(I a,I b,I c) {
    std::set<I> roots;
    auto add=[&](I n,I d){if(n%d==0 && n/d>=1)roots.insert(n/d);};
    if(a==0){
        if(b==0){if(c==0)return std::nullopt;return roots;}
        add(-c,b);return roots;
    }
    I d=b*b-4*a*c;
    if(d>=0){I s=isqrt(d);if(s*s==d){add(-b+s,2*a);add(-b-s,2*a);}}
    return roots;
}
std::array<I,3> coefficients(const Particle& p) {
    std::array<I,3> total{};
    for(int k=0;k<3;++k){
        I a=p[k+6],b=a+2*p[k+3],c=2*p[k],s=(a?a:b?b:c)<0?-1:1;
        total[0]+=s*a;total[1]+=s*b;total[2]+=s*c;
    }
    return total;
}
int main(){
    std::ifstream f("input.txt");std::string line;
    std::regex number("-?[0-9]+");std::vector<Particle> ps;
    while(std::getline(f,line)){
        if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
        Particle p{};size_t k=0;
        for(std::sregex_iterator it(line.begin(),line.end(),number),end;it!=end;++it){
            long long v=std::stoll(it->str());
            if(k>=9 || v < -100000000LL || v > 100000000LL)throw std::invalid_argument("particle value outside supported range");
            p[k++]=v;
        }
        if(k!=9)throw std::invalid_argument("invalid particle line");
        ps.push_back(p);
    }
    if(ps.empty())throw std::invalid_argument("empty swarm");
    if(PART==1){
        auto best=std::min_element(ps.begin(),ps.end(),[](auto const& a,auto const& b){return coefficients(a)<coefficients(b);});
        std::cout<<std::distance(ps.begin(),best)<<'\n';
    }else{
        std::map<I,std::vector<std::pair<size_t,size_t>>> events;
        for(size_t i=0;i<ps.size();++i)for(size_t j=i+1;j<ps.size();++j){
            Times valid;
            for(int k=0;k<3;++k){
                I a=ps[i][k+6]-ps[j][k+6],v=ps[i][k+3]-ps[j][k+3],x=ps[i][k]-ps[j][k];
                auto axis=times(a,a+2*v,2*x);
                if(!axis)continue;
                if(!valid)valid=axis;
                else {
                    std::set<I> both;
                    std::set_intersection(valid->begin(),valid->end(),axis->begin(),axis->end(),std::inserter(both,both.end()));
                    valid=std::move(both);
                }
                if(valid->empty())break;
            }
            if(!valid)valid=std::set<I>{1};
            for(I t:*valid)events[t].emplace_back(i,j);
        }
        std::vector<bool> alive(ps.size(),true);
        size_t count=ps.size();
        for(auto const& item:events){
            std::set<size_t> remove;
            for(auto [i,j]:item.second)if(alive[i]&&alive[j]){remove.insert(i);remove.insert(j);}
            for(auto k:remove)alive[k]=false;
            count-=remove.size();
        }
        std::cout<<count<<'\n';
    }
}
