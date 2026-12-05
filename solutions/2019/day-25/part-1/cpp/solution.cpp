// 2019 Day 25 Part 1: Cryostasis
// Original story: https://adventofcode.com/2019/day/25
// Problem: Pass security checkpoint to obtain code.
// Approach: Explore text adventure with VM snapshots, collect safe items, test inventory subsets at checkpoint.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <queue>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using Number = std::int64_t;
struct Timeout : std::runtime_error { using std::runtime_error::runtime_error; };
Number add(Number a,Number b) {
    if ((b>0 && a>std::numeric_limits<Number>::max()-b) ||
        (b<0 && a<std::numeric_limits<Number>::min()-b))
        throw std::overflow_error("Intcode addition overflow");
    return a+b;
}
Number multiply(Number a,Number b) {
    const Number lo=std::numeric_limits<Number>::min(), hi=std::numeric_limits<Number>::max();
    if ((a>0 && ((b>0 && a>hi/b)||(b<0 && b<lo/a))) ||
        (a<0 && ((b>0 && a<lo/b)||(b<0 && a<hi/b))))
        throw std::overflow_error("Intcode multiplication overflow");
    return a*b;
}
class VM {
    std::map<Number,Number> mem;
    Number ip=0,base=0;
    Number get(Number a) const {
        if(a<0)throw std::runtime_error("negative Intcode address");
        auto it=mem.find(a);
        return it==mem.end()?0:it->second;
    }
public:
    bool dead=false;
    explicit VM(const std::vector<Number>& program) {
        for(std::size_t j=0;j<program.size();++j)mem[static_cast<Number>(j)]=program[j];
    }
    std::string command(std::string line={}) {
        if(!line.empty())line.push_back('\n');
        std::size_t n=0;
        std::string out;
        for(int limit=0;limit<2000000;++limit){
            const Number instr=get(ip);
            const int op=static_cast<int>(instr%100);
            auto addr=[&](int j,bool write=false)->Number {
                Number divisor=10;
                for(int k=0;k<j;++k)divisor*=10;
                Number mode=instr/divisor%10, p=add(ip,j), x=get(p);
                if(mode==0)return x;
                if(mode==1&&!write)return p;
                if(mode==2)return add(base,x);
                throw std::runtime_error("invalid Intcode mode");
            };
            auto read=[&](int j){return get(addr(j));};
            auto save=[&](int j,Number v){
                Number a=addr(j,true);
                if(a<0)throw std::runtime_error("negative Intcode address");
                mem[a]=v;
            };
            if(op==99){dead=true;return out;}
            if(op==3){
                if(n==line.size())return out;
                save(1,static_cast<unsigned char>(line[n++]));
                ip=add(ip,2);
            }else if(op==4){
                Number v=read(1);
                if(v<0||v>127)throw std::runtime_error("non-ASCII adventure output");
                out.push_back(static_cast<char>(v));ip=add(ip,2);
            }else if(op==9){base=add(base,read(1));ip=add(ip,2);}
            else if(op==5||op==6)ip=((read(1)!=0)==(op==5))?read(2):add(ip,3);
            else if(op==1||op==2||op==7||op==8){
                Number a=read(1),b=read(2),v=0;
                if(op==1)v=add(a,b);
                else if(op==2)v=multiply(a,b);
                else if(op==7)v=a<b;
                else v=a==b;
                save(3,v);ip=add(ip,4);
            }else throw std::runtime_error("unknown Intcode opcode");
        }
        throw Timeout("Intcode command did not return to its prompt");
    }
};
struct Room { std::string name;std::vector<std::string> doors,items; };
Room room(const std::string& text){
    std::istringstream in(text);
    Room r;
    std::vector<std::string>* dest=nullptr;
    std::string line;
    while(std::getline(in,line)){
        if(line.size()>6 && line.compare(0,3,"== ")==0 && line.compare(line.size()-3,3," ==")==0){
            r={line.substr(3,line.size()-6),{}, {}};dest=nullptr;
        } else if(line=="Doors here lead:")dest=&r.doors;
        else if(line=="Items here:")dest=&r.items;
        else if(dest && line.rfind("- ",0)==0)dest->push_back(line.substr(2));
        else if(!line.empty())dest=nullptr;
    }
    if(r.name.empty())throw std::runtime_error("no room in adventure output: "+text);
    return r;
}
std::string code(const std::string& text){
    static const std::regex pattern("typing ([0-9]+) on the keypad");
    std::smatch found;
    return std::regex_search(text,found,pattern)?found[1].str():"";
}
bool has(const std::string& t,const std::string& s){return t.find(s)!=std::string::npos;}
std::string solve(const std::vector<Number>& program) {
    const std::set<std::string> blocked={"infinite loop","giant electromagnet","escape pod","molten lava","photons"};
    VM start(program);
    const std::string intro=start.command();
    if(const auto answer=code(intro);!answer.empty())return answer;
    const std::string origin=room(intro).name,checkpoint="Security Checkpoint";
    std::map<std::string,std::map<std::string,std::string>> graph;
    std::map<std::string,std::string> items;
    std::set<std::string> found={origin};
    std::queue<std::pair<VM,std::string>> pending;
    pending.emplace(start,intro);
    std::string pressure;
    while(!pending.empty()){
        auto current=std::move(pending.front());pending.pop();
        auto r=room(current.second);
        auto& edges=graph[r.name];
        for(const auto& item:r.items){
            if(blocked.count(item))continue;
            VM test=current.first;
            try{
                if(!has(test.command("take "+item),"You take the "+item+".")||test.dead)continue;
                if(!has(test.command("drop "+item),"You drop the "+item+".")||test.dead)continue;
            }catch(const Timeout&){continue;}
            items[item]=r.name;
        }
        for(const auto& door:r.doors){
            VM next=current.first;
            auto result=next.command(door);
            if(const auto answer=code(result);!answer.empty())return answer;
            if(has(result,"Alert!")||has(result,"ejected back")){
                if(r.name==checkpoint)pressure=door;
                continue;
            }
            if(next.dead)continue;
            auto dest=room(result).name;
            edges[door]=dest;
            if(found.insert(dest).second)pending.emplace(std::move(next),std::move(result));
        }
    }
    if(pressure.empty())throw std::runtime_error("pressure floor not found");
    VM active=start;
    auto position=origin;
    auto walk=[&](const std::string& goal){
        std::queue<std::pair<std::string,std::vector<std::string>>> q;
        q.emplace(position,std::vector<std::string>{});
        std::set<std::string> visited={position};
        while(!q.empty()){
            auto node=std::move(q.front());q.pop();
            if(node.first==goal){
                for(const auto& d:node.second)active.command(d);
                position=goal;return;
            }
            for(const auto& edge:graph.at(node.first)){
                if(!visited.insert(edge.second).second)continue;
                auto path=node.second;path.push_back(edge.first);
                q.emplace(edge.second,std::move(path));
            }
        }
        throw std::runtime_error("no route to "+goal);
    };
    auto operate=[&](const std::string& op,const std::string& item){
        if(!has(active.command(op+" "+item),"You "+op+" the "+item+"."))
            throw std::runtime_error("could not "+op+" "+item);
    };
    std::vector<std::string> inventory;
    for(const auto& item:items){
        walk(item.second);operate("take",item.first);inventory.push_back(item.first);
    }
    walk(checkpoint);
    for(const auto& item:inventory)operate("drop",item);
    if(inventory.size()>=63)throw std::runtime_error("too many inventory items for exhaustive search");
    std::uint64_t prev=0;
    for(std::uint64_t i=0;i<(std::uint64_t{1}<<inventory.size());++i){
        auto mask=i^(i>>1),change=mask^prev;
        if(change){
            std::size_t j=0;while((change>>j)>1)++j;
            operate(mask&change?"take":"drop",inventory[j]);
        }
        auto result=active.command(pressure);
        if(const auto answer=code(result);!answer.empty())return answer;
        if(active.dead)throw std::runtime_error("adventure ended without a passcode");
        prev=mask;
    }
    throw std::runtime_error("no inventory satisfies the pressure floor");
}
int main(){
    std::ifstream in("input.txt");
    if(!in)throw std::runtime_error("input.txt missing");
    std::vector<Number> program;
    std::string field;
    while(std::getline(in,field,','))program.push_back(std::stoll(field));
    std::cout<<solve(program)<<'\n';
}
