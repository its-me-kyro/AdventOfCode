// 2022 Day 11 Part 1: Monkey in the Middle
// Original story: https://adventofcode.com/2022/day/11
// Problem: Find product of top two inspection counts after 20 rounds.
// Approach: Simulate item queues, operation and divide-by-three relief, then route by divisibility.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
constexpr int part=1;
using U64=std::uint64_t;
U64 madd(U64 a,U64 b,U64 m){return a>=m-b?a-(m-b):a+b;}
U64 mmul(U64 a,U64 b,U64 m){
    U64 r=0;
    while(b){if(b&1)r=madd(r,a,m);b>>=1;if(b)a=madd(a,a,m);}
    return r;
}
struct Nat{
    static constexpr U64 base=1000000000;
    std::vector<U64> v;
    Nat()=default;
    explicit Nat(const std::string&s){
        for(std::size_t i=s.size();i>0;){auto n=std::min<std::size_t>(i,9);v.push_back(std::stoull(s.substr(i-n,n)));i-=n;}
        clean();
    }
    void clean(){while(!v.empty()&&v.back()==0)v.pop_back();}
    Nat operator+(const Nat&b)const{
        Nat r;U64 carry=0;
        for(std::size_t i=0;i<std::max(v.size(),b.v.size())||carry;++i){
            U64 n=carry+(i<v.size()?v[i]:0)+(i<b.v.size()?b.v[i]:0);
            r.v.push_back(n%base);carry=n/base;
        }
        return r;
    }
    Nat operator*(const Nat&b)const{
        Nat r;r.v.resize(v.size()+b.v.size());
        for(std::size_t i=0;i<v.size();++i){
            U64 carry=0;
            for(std::size_t j=0;j<b.v.size();++j){
                U64 n=r.v[i+j]+v[i]*b.v[j]+carry;
                r.v[i+j]=n%base;carry=n/base;
            }
            if(!b.v.empty())r.v[i+b.v.size()]=carry;
        }
        r.clean();return r;
    }
    void divide3(){
        U64 carry=0;
        for(auto i=v.rbegin();i!=v.rend();++i){U64 n=carry*base+*i;*i=n/3;carry=n%3;}
        clean();
    }
    U64 mod(U64 modulus)const {
        U64 r=0;
        for(auto i=v.rbegin();i!=v.rend();++i)r=madd(mmul(r,base%modulus,modulus),*i%modulus,modulus);
        return r;
    }
    std::string str()const{
        if(v.empty())return "0";
        std::string s=std::to_string(v.back());
        for(std::size_t i=v.size()-1;i>0;--i){auto n=std::to_string(v[i-1]);s+=std::string(9-n.size(),'0')+n;}
        return s;
    }
};
struct Item{Nat value;std::vector<U64> rem;};
struct Monkey{
    std::deque<Item> items;
    Nat rhs;
    std::vector<U64> rhsRem;
    U64 d,count=0;
    int yes,no;
    char op;
    bool self;
};
int main(int argc,char**argv){
    unsigned rounds=part==1?20:10000;
    for(int i=1;i<argc;++i)if(std::string(argv[i])=="--rounds"&&i+1<argc)rounds=std::stoul(argv[++i]);else throw std::runtime_error("invalid argument");
    std::ifstream in("input.txt");if(!in)throw std::runtime_error("missing input");
    std::string data((std::istreambuf_iterator<char>(in)),{});
    const std::regex format(R"(Monkey ([0-9]+):\s+Starting items: *([0-9, ]*)\s+Operation: new = old ([+*]) (old|[0-9]+)\s+Test: divisible by ([0-9]+)\s+If true: throw to monkey ([0-9]+)\s+If false: throw to monkey ([0-9]+))");
    std::map<int,Monkey> table;
    std::size_t end=0;
    for(auto it=std::sregex_iterator(data.begin(),data.end(),format);it!=std::sregex_iterator();++it){
        const auto&m=*it;
        if(data.substr(end,m.position()-end).find_first_not_of(" \t\r\n")!=std::string::npos)throw std::runtime_error("invalid block");
        end=m.position()+m.length();
        int id=std::stoi(m[1]);Monkey k{};
        k.op=m[3].str()[0];k.self=m[4]=="old";if(!k.self)k.rhs=Nat(m[4]);
        k.d=std::stoull(m[5]);k.yes=std::stoi(m[6]);k.no=std::stoi(m[7]);
        if(k.d==0||table.count(id))throw std::runtime_error("zero divisor or duplicate ID");
        std::istringstream vals(m[2]);std::string token;
        while(std::getline(vals,token,',')){auto first=token.find_first_not_of(' ');if(first!=std::string::npos)k.items.push_back({Nat(token.substr(first,token.find_last_not_of(' ')-first+1)),{}});}
        table.emplace(id,std::move(k));
    }
    if(data.substr(end).find_first_not_of(" \t\r\n")!=std::string::npos||table.size()<2)
        throw std::runtime_error("invalid notes");
    std::vector<Monkey*> monkeys;
    std::map<int,int> index;
    for(auto& [id,m]:table){index.emplace(id,monkeys.size());monkeys.push_back(&m);}
    for(Monkey*m:monkeys){
        m->yes=index.at(m->yes);m->no=index.at(m->no);
        if(part!=1)for(Monkey* n:monkeys){
            m->rhsRem.push_back(m->rhs.mod(n->d));
            for(Item& item:m->items)item.rem.push_back(item.value.mod(n->d));
        }
    }
    for(unsigned round=0;round<rounds;++round)for(std::size_t i=0;i<monkeys.size();++i){
        Monkey& m=*monkeys[i];
        while(!m.items.empty()){
            Item x=std::move(m.items.front());m.items.pop_front();
            bool passes=false;
            if(part==1){
                const Nat& b=m.self?x.value:m.rhs;
                x.value=m.op=='+'?x.value+b:x.value*b;
                x.value.divide3();passes=x.value.mod(m.d)==0;
            }else{
                for(std::size_t j=0;j<monkeys.size();++j){
                    U64 a=x.rem[j],b=m.self?a:m.rhsRem[j],d=monkeys[j]->d;
                    x.rem[j]=m.op=='+'?madd(a,b,d):mmul(a,b,d);
                }
                passes=x.rem[i]==0;
            }
            ++m.count;
            monkeys[passes?m.yes:m.no]->items.push_back(std::move(x));
        }
    }
    std::vector<U64> counts;for(const Monkey*m:monkeys)counts.push_back(m->count);
    std::sort(counts.begin(),counts.end(),std::greater<U64>());
    std::cout<<(Nat(std::to_string(counts[0]))*Nat(std::to_string(counts[1]))).str()<<'\n';
}
