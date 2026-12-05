// 2021 Day 19 Part 1: Beacon Scanner
// Original story: https://adventofcode.com/2021/day/19
// Problem: Count unique beacons after aligning scanners.
// Approach: Try 24 proper rotations, vote on translation for overlapping beacon pairs, accept 12 matches and merge.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using I=long long;
using Vec=std::array<I,3>;
using Points=std::vector<Vec>;
constexpr int PART=1;
struct Hash{
    std::size_t operator()(const Vec& a)const{
        std::uint64_t x=14695981039346656037ULL;
        for(I z:a){x^=static_cast<std::uint64_t>(z);x*=1099511628211ULL;x^=x>>32;}
        return static_cast<std::size_t>(x);
    }
};
std::optional<std::pair<Points,Vec>> match(const Points& a,const Points& b){
    std::array<int,3> p{0,1,2};
    do{
        int parity=(p[0]>p[1])+(p[0]>p[2])+(p[1]>p[2]);parity=parity%2?-1:1;
        for(int x:{1,-1})for(int y:{1,-1}){
            const Vec s{x,y,parity*x*y};Points rb;rb.reserve(b.size());
            for(const auto& v:b)rb.push_back({v[p[0]]*s[0],v[p[1]]*s[1],v[p[2]]*s[2]});
            std::unordered_map<Vec,int,Hash> hits;
            hits.reserve(a.size()*b.size());
            for(const auto& u:a)for(const auto& v:rb){
                const Vec d{u[0]-v[0],u[1]-v[1],u[2]-v[2]};
                if(++hits[d]>=12){
                    for(auto& w:rb)for(int k=0;k<3;k++)w[k]+=d[k];
                    return std::pair<Points,Vec>{std::move(rb),d};
                }
            }
        }
    }while(std::next_permutation(p.begin(),p.end()));
    return std::nullopt;
}
int main(){
    std::ifstream in("input.txt");std::vector<Points> local;
    for(std::string s;std::getline(in,s);){
        if(!s.empty()&&s.back()=='\r')s.pop_back();
        if(s.rfind("--- scanner ",0)==0)local.emplace_back();
        else if(s.find_first_not_of(" \t")!=std::string::npos){
            std::replace(s.begin(),s.end(),',',' ');
            std::istringstream row(s);Vec p{};std::string extra;
            if(local.empty()||!(row>>p[0]>>p[1]>>p[2])||(row>>extra))throw std::runtime_error("Invalid beacon");
            for(auto x:p)if(x < -1000000000000LL||x>1000000000000LL)throw std::runtime_error("Coordinate out of bounds");
            local.back().push_back(p);
        }
    }
    if(local.empty())throw std::runtime_error("No scanners");
    for(const auto& p:local)
        if(p.empty()||std::set<Vec>(p.begin(),p.end()).size()!=p.size())throw std::runtime_error("Empty scanner or duplicate reading");
    std::vector<Points> world(local.size());std::vector<Vec> origins(local.size());
    world[0]=local[0];std::vector<std::size_t> queue{0};
    for(std::size_t k=0;k<queue.size();k++)for(std::size_t j=1;j<local.size();j++)if(world[j].empty()){
        auto m=match(world[queue[k]],local[j]);
        if(m){world[j]=std::move(m->first);origins[j]=m->second;queue.push_back(j);}
    }
    if(queue.size()!=local.size())throw std::runtime_error("Disconnected scanner overlap graph");
    if(PART==1){
        std::set<Vec> all;
        for(const auto& p:world)all.insert(p.begin(),p.end());
        std::cout<<all.size()<<'\n';
    }else{
        I best=0;
        for(const auto& a:origins)for(const auto& b:origins)
            best=std::max(best,std::llabs(a[0]-b[0])+std::llabs(a[1]-b[1])+std::llabs(a[2]-b[2]));
        std::cout<<best<<'\n';
    }
}
