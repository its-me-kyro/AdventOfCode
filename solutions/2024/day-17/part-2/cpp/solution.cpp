// 2024 Day 17 Part 2: Chronospatial Computer
// Original story: https://adventofcode.com/2024/day/17
// Problem: Find smallest A reproducing program output.
// Approach: Analyze loop's base-eight output structure; build A from suffix matches and verify full execution.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
int main() {
    using U=std::uint64_t;
    std::ifstream input("input.txt");
    const std::string text((std::istreambuf_iterator<char>(input)), {});
    std::array<U,3> reg{};
    std::smatch match;
    for(int i=0;i<3;++i) {
        if(!std::regex_search(text,match,std::regex(std::string("Register ")+char('A'+i)+":\\s*(\\d+)")))
            throw std::runtime_error("missing register");
        reg[i]=std::stoull(match[1]);
    }
    if(!std::regex_search(text,match,std::regex("Program:\\s*([0-9, \\t]+)"))) throw std::runtime_error("missing program");
    std::stringstream stream(match[1].str());
    std::string token;
    std::vector<int> p;
    while(std::getline(stream,token,',')) {
        int x=std::stoi(token);
        if(x<0||x>7) throw std::runtime_error("invalid program");
        p.push_back(x);
    }
    const int n=static_cast<int>(p.size());
    if(!n || n%2) throw std::runtime_error("invalid program");
    const auto run=[&](U a,std::size_t maximum=std::numeric_limits<std::size_t>::max()) {
        U b=reg[1],c=reg[2];
        int ip=0;
        std::set<std::tuple<int,U,U,U>> seen;
        std::vector<int> output;
        while(ip>=0 && ip<n) {
            if(ip+1>=n)throw std::runtime_error("incomplete instruction");
            if(!seen.emplace(ip,a,b,c).second) throw std::runtime_error("program does not halt");
            const int op=p[ip],o=p[ip+1];
            const auto combo=[&]() -> U {
                if(o<4)return static_cast<U>(o);
                if(o==4)return a;
                if(o==5)return b;
                if(o==6)return c;
                throw std::runtime_error("reserved combo operand");
            };
            const auto divide=[&](U k){return k>=64?U{0}:a>>k;};
            switch(op) {
            case 0:a=divide(combo());break;
            case 1:b^=static_cast<U>(o);break;
            case 2:b=combo()%8;break;
            case 3:if(a){ip=o;continue;}break;
            case 4:b^=c;break;
            case 5:output.push_back(static_cast<int>(combo()%8));if(output.size()>maximum)return output;break;
            case 6:b=divide(combo());break;
            case 7:c=divide(combo());break;
            }
            ip+=2;
        }
        return output;
    };
    if(PART==1) {
        const auto v=run(reg[0]);
        for(std::size_t i=0;i<v.size();++i){if(i)std::cout<<',';std::cout<<v[i];}
        std::cout<<'\n';return 0;
    }
    int jumps=0,outs=0,adv=0;
    unsigned ready=0;
    for(int i=0;i<n;i+=2) {
        const int op=p[i],o=p[i+1];
        unsigned reads=0;
        if(op==3){++jumps;if(i!=n-2||o!=0)throw std::runtime_error("unsupported loop");}
        if(op==5)++outs;
        if(op==0){++adv;if(o!=3)throw std::runtime_error("unsupported divide");}
        if(op==0||op==2||op==5||op==6||op==7) {
            if(o==7)throw std::runtime_error("reserved combo operand");
            if(o==5||o==6)reads|=1u<<(o-5);
        }
        if(op==1||op==4)reads|=1;
        if(op==4)reads|=2;
        if(reads&~ready)throw std::runtime_error("loop carries B or C");
        if(op==1||op==2||op==4||op==6)ready|=1;
        if(op==7)ready|=2;
    }
    if(jumps!=1||outs!=1||adv!=1)throw std::runtime_error("unsupported loop");
    std::vector<U> candidates{0};
    for(int k=n-1;k>=0&&!candidates.empty();--k) {
        const std::vector<int> target(p.begin()+k,p.end());
        std::vector<U> next;
        for(U q:candidates) for(U digit=0;digit<8;++digit) {
            if(q>(std::numeric_limits<U>::max()-digit)/8)
                throw std::runtime_error("octal prefix exceeds supported uint64 range");
            const U x=q*8+digit;
            if(run(x,target.size())==target)next.push_back(x);
        }
        candidates=std::move(next);
    }
    if(candidates.empty())throw std::runtime_error("no quine");
    const U answer=*std::min_element(candidates.begin(),candidates.end());
    if(run(answer)!=p)throw std::runtime_error("quine verification failed");
    std::cout<<answer<<'\n';
}
