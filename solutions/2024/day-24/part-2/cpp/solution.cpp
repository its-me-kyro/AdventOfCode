// 2024 Day 24 Part 2: Crossed Wires
// Original story: https://adventofcode.com/2024/day/24
// Problem: Find four swapped output pairs in ripple-carry adder.
// Approach: Trace expected XOR/AND/OR full-adder structure, search candidate output swaps and validate arithmetic across inputs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <random>
#include <regex>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

struct Gate { std::string a, op, b; };
using Values = std::map<std::string,int>;
using Gates = std::map<std::string,Gate>;
using Bits = std::map<int,std::string>;

std::pair<Values,Gates> read() {
    std::ifstream in("input.txt");
    if (!in) throw std::runtime_error("input.txt not found");
    Values init;
    Gates gates;
    const std::regex value(R"(\s*(\w+)\s*:\s*([01])\s*)");
    const std::regex gate(R"(\s*(\w+)\s+(AND|OR|XOR)\s+(\w+)\s*->\s*(\w+)\s*)");
    for (std::string line; std::getline(in,line);) {
        if(line.find_first_not_of(" \t\r")==std::string::npos) continue;
        std::smatch m;
        if(std::regex_match(line,m,value)) {
            std::string w=m[1];
            if(init.count(w)||gates.count(w)) throw std::runtime_error("duplicate driver: "+w);
            init[w]=m[2].str()=="1";
        } else if(std::regex_match(line,m,gate)) {
            std::string w=m[4];
            if(init.count(w)||gates.count(w)) throw std::runtime_error("duplicate driver: "+w);
            gates[w]={m[1],m[2],m[3]};
        } else throw std::runtime_error("invalid gate or initial wire: "+line);
    }
    return {init,gates};
}
template<typename T> Bits positions(const T& items, char prefix) {
    Bits d;
    for (const auto& entry : items) {
        const std::string& w=entry.first;
        if(w.size()<2||w[0]!=prefix||w.find_first_not_of("0123456789",1)!=std::string::npos) continue;
        int i=std::stoi(w.substr(1));
        if(i>100000||!d.emplace(i,w).second) throw std::runtime_error("invalid/duplicate logical bit");
    }
    return d;
}
Values evaluate(Values values,const Gates& gates) {
    auto pending=gates;
    while(!pending.empty()) {
        auto old=pending.size();
        for(auto i=pending.begin();i!=pending.end();) {
            const auto& g=i->second;
            auto a=values.find(g.a),b=values.find(g.b);
            if(a==values.end()||b==values.end()){++i;continue;}
            int x=a->second,y=b->second;
            values[i->first]=g.op=="AND"?(x&y):g.op=="OR"?(x|y):(x^y);
            i=pending.erase(i);
        }
        if(pending.size()==old) throw std::runtime_error("circuit has a cycle or a missing wire");
    }
    return values;
}
std::vector<std::string> numbered(const Bits& bits,int n) {
    if(static_cast<int>(bits.size())!=n) throw std::runtime_error("non-contiguous adder bit indices");
    std::vector<std::string> out;
    for(int i=0;i<n;++i) {
        auto pos=bits.find(i);
        if(pos==bits.end()) throw std::runtime_error("non-contiguous adder bit indices");
        out.push_back(pos->second);
    }
    return out;
}
std::string repair(const Values& init,const Gates& gates,int budget) {
    const int N=static_cast<int>(gates.size());
    const auto X=positions(init,'x'),Y=positions(init,'y'),Z=positions(gates,'z');
    const int n=static_cast<int>(X.size());
    if(!n||N!=5*n-3) throw std::runtime_error("not a canonical ripple-carry adder");
    const auto x=numbered(X,n),y=numbered(Y,n),zz=numbered(Z,n+1);
    std::vector<std::string> names;
    std::unordered_map<std::string,int> ids;
    for(const auto& [w,g]:gates){ids.emplace(w,static_cast<int>(names.size()));names.push_back(w);}
    std::vector<int> z;
    for(const auto& w:zz)z.push_back(ids.at(w));
    using Signature=std::tuple<std::string,std::string,std::string>;
    const auto key=[](const std::string& o,const std::string& a,const std::string& b){
        return Signature(o,std::min(a,b),std::max(a,b));
    };
    std::map<Signature,int> lookup;
    for(const auto& [w,g]:gates)
        if(!lookup.emplace(key(g.op,g.a,g.b),ids.at(w)).second)
            throw std::runtime_error("duplicate commutative gate");
    const auto get=[&](const std::string& o,const std::string& a,const std::string& b){
        auto i=lookup.find(key(o,a,b));return i==lookup.end()?-1:i->second;
    };
    std::vector<int> p,g;
    for(int i=0;i<n;++i){
        p.push_back(get("XOR",x[i],y[i]));g.push_back(get("AND",x[i],y[i]));
        if(p.back()<0||g.back()<0)throw std::runtime_error("missing input half-adder");
    }
    std::vector<std::array<int,4>> pairs;
    std::vector<std::array<int,3>> ors;
    for(const auto& [w,h]:gates)if(ids.count(h.a)&&ids.count(h.b)&&h.a!=h.b) {
        int a=ids.at(h.a),b=ids.at(h.b),c=ids.at(w),d=get("AND",h.a,h.b);
        if(h.op=="XOR"&&d>=0)pairs.push_back({a,b,c,d});
        if(h.op=="OR")ors.push_back({a,b,c});
    }
    if(static_cast<int>(pairs.size())!=n-1||static_cast<int>(ors.size())!=n-1)
        throw std::runtime_error("unsupported adder gate structure");
    std::vector<int> partner(N,-1);
    std::vector<bool> used(N);
    std::vector<std::pair<int,int>> trail;
    int swaps=0,best=budget+1,nodes=0;
    std::string answer;
    bool foundAny=false,ambiguous=false;
    const auto bind=[&](int a,int b){
        if(partner[a]>=0)return partner[a]==b;
        if(partner[b]>=0)return false;
        if(a!=b) {if(swaps>=budget||swaps>=best)return false;++swaps;}
        partner[a]=b;partner[b]=a;trail.emplace_back(a,b);return true;
    };
    const auto rollback=[&](std::size_t mark){
        while(trail.size()>mark){
            auto [a,b]=trail.back();trail.pop_back();
            partner[a]=partner[b]=-1;if(a!=b)--swaps;
        }
    };
    const auto verify=[&](){
        Gates fixed;
        for(int j=0;j<N;++j)fixed[names[partner[j]]]=gates.at(names[j]);
        std::mt19937 rng(2424);
        for(int t=0;t<25+2*n;++t) {
            auto v=init;
            std::vector<int> expected;
            int carry=0;
            for(int i=0;i<n;++i) {
                int a=0,b=0;
                if(t==1){a=1;}
                else if(t==2){b=1;}
                else if(t==3){a=1;b=(i==0);}
                else if(t==4){a=b=1;}
                else if(t>=5&&t<5+n){a=b=(i==t-5);}
                else if(t>=5+n&&t<5+2*n){a=(i<=t-5-n);b=(i==0);}
                else if(t>=5+2*n){a=static_cast<int>(rng()&1u);b=static_cast<int>(rng()&1u);}
                v[x[i]]=a;v[y[i]]=b;
                int sum=a+b+carry;expected.push_back(sum&1);carry=sum>>1;
            }
            expected.push_back(carry);
            try{
                const auto values=evaluate(v,fixed);
                for(int i=0;i<=n;++i)if(values.at(names[z[i]])!=expected[i])return false;
            } catch(const std::exception&) {return false;}
        }
        return true;
    };
    const auto cost=[&](int a,int b){return int((partner[a]<0?a:partner[a])!=b);};
    std::function<void(int,int)> walk=[&](int i,int carry){
        if(++nodes>2000000)throw std::runtime_error("repair search limit exceeded");
        if(swaps>best)return;
        if(i==n){
            auto mark=trail.size();
            if(bind(carry,z[n])&&swaps<=best&&std::none_of(partner.begin(),partner.end(),[](int v){return v<0;})){
                std::string found;
                for(int j=0;j<N;++j)if(partner[j]!=j){if(!found.empty())found+=',';found+=names[j];}
                if((swaps<best||(found!=answer&&!ambiguous))&&verify()){
                    if(swaps<best){best=swaps;answer=found;foundAny=true;ambiguous=false;}
                    else if(found!=answer)ambiguous=true;
                }
            }
            rollback(mark);return;
        }
        if(ambiguous&&swaps>=best)return;
        std::vector<std::array<int,5>> here;
        for(const auto& pair:pairs)if(!used[pair[2]]) {
            auto [a,b,c,h]=pair;
            here.push_back({cost(p[i],a)+cost(carry,b)+cost(c,z[i]),a,b,c,h});
            here.push_back({cost(p[i],b)+cost(carry,a)+cost(c,z[i]),b,a,c,h});
        }
        std::sort(here.begin(),here.end());
        for(const auto& cand:here){
            int u=cand[1],v=cand[2],c=cand[3],h=cand[4];
            auto mark=trail.size();
            if(bind(p[i],u)&&bind(carry,v)&&bind(c,z[i])){
                used[c]=true;
                std::vector<std::array<int,4>> joins;
                for(const auto& edge:ors)if(!used[edge[2]]){
                    auto [a,b,o]=edge;
                    joins.push_back({cost(g[i],a)+cost(h,b),a,b,o});
                    joins.push_back({cost(g[i],b)+cost(h,a),b,a,o});
                }
                std::sort(joins.begin(),joins.end());
                for(const auto& join:joins) {
                    auto mid=trail.size();int o=join[3];
                    if(bind(g[i],join[1])&&bind(h,join[2])){used[o]=true;walk(i+1,o);used[o]=false;}
                    rollback(mid);
                }
                used[c]=false;
            }
            rollback(mark);
        }
    };
    if(bind(p[0],z[0]))walk(1,g[0]);
    if(!foundAny||ambiguous||best!=budget)throw std::runtime_error("no unique minimal repair with the requested number of swaps");
    return answer;
}

int main(int argc,char** argv) {
    const auto [init,gates]=read();
    if(PART==1) {
        const auto v=evaluate(init,gates);
        const auto z=positions(v,'z');
        std::string n="0";
        for(int i=z.empty()?-1:z.rbegin()->first;i>=0;--i){
            auto pos=z.find(i);
            int carry=pos==z.end()?0:v.at(pos->second);
            for(auto j=n.rbegin();j!=n.rend();++j){
                int x=2*(*j-'0')+carry;*j=static_cast<char>('0'+x%10);carry=x/10;
            }
            if(carry)n.insert(n.begin(),static_cast<char>('0'+carry));
        }
        std::cout<<n<<'\n';
    } else {
        int budget=4;
        if(argc!=1){
            if(argc!=3||std::string(argv[1])!="--swaps"||std::string(argv[2]).size()!=1||argv[2][0]<'0'||argv[2][0]>'4')
                throw std::runtime_error("use --swaps 0..4");
            budget=argv[2][0]-'0';
        }
        std::cout<<repair(init,gates,budget)<<'\n';
    }
}
