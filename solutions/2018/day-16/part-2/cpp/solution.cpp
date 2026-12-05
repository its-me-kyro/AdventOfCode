// 2018 Day 16 Part 2: Chronal Classification
// Original story: https://adventofcode.com/2018/day/16
// Problem: Deduce opcode mapping and run program.
// Approach: Intersect candidate sets then solve one-to-one assignment and interpret.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;

#include <algorithm>
#include <array>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using L=long long;
struct Op {const char*name;bool a,b;char kind;};
const std::array<Op,16> ops={{{"addr",1,1,'+'},{"addi",1,0,'+'},{"mulr",1,1,'*'},{"muli",1,0,'*'},
    {"banr",1,1,'&'},{"bani",1,0,'&'},{"borr",1,1,'|'},{"bori",1,0,'|'},
    {"setr",1,0,'s'},{"seti",0,0,'s'},{"gtir",0,1,'>'},{"gtri",1,0,'>'},{"gtrr",1,1,'>'},
    {"eqir",0,1,'='},{"eqri",1,0,'='},{"eqrr",1,1,'='}}};
template<std::size_t N>
bool apply(int op,std::array<L,N>&r,L a,L b,L c){
    const auto&f=ops.at(op);
    auto idx=[](L i){return i>=0&&i<static_cast<L>(N);};
    if(!idx(c)||(f.a&&!idx(a))||(f.b&&!idx(b)))return false;
    L x=f.a?r[a]:a,y=f.b?r[b]:b,z=0;
    switch(f.kind){
        case '+':z=x+y;break;case '*':z=x*y;break;case '&':z=x&y;break;
        case '|':z=x|y;break;case 's':z=x;break;case '>':z=x>y;break;case '=':z=x==y;break;
    }
    r[c]=z;return true;
}

#include <regex>
std::array<L,4> numbers(const std::string&line){
    const std::regex num("-?[0-9]+");std::array<L,4> result{};int i=0;
    for(auto it=std::sregex_iterator(line.begin(),line.end(),num);it!=std::sregex_iterator();++it){
        if(i==4)throw std::runtime_error("Expected four numbers");
        result[i++]=std::stoll(it->str());
    }
    if(i!=4)throw std::runtime_error("Expected four numbers");
    return result;
}
int main(){
    std::array<unsigned,16> possible;possible.fill(65535);
    std::vector<std::array<L,4>> program;int count=0;
    std::ifstream in("input.txt");std::string line;
    while(std::getline(in,line)){
        if(line.find_first_not_of(" \r\t")==std::string::npos)continue;
        if(line.rfind("Before",0)==0){
            auto before=numbers(line);std::getline(in,line);auto a=numbers(line);std::getline(in,line);auto after=numbers(line);
            unsigned same=0;int match=0;
            for(int op=0;op<16;++op){
                auto r=before;
                if(apply(op,r,a[1],a[2],a[3])&&r==after){same|=1u<<op;++match;}
            }
            count+=match>=3;possible.at(a[0])&=same;
        }else program.push_back(numbers(line));
    }
    if(PART==1){std::cout<<count<<'\n';return 0;}
    auto bit_count=[](unsigned x){int n=0;while(x){++n;x&=x-1;}return n;};
    std::array<int,16> chosen,answer;chosen.fill(-1);
    int solutions=0;
    std::function<void(unsigned)> solve=[&](unsigned used){
        if(solutions>1)return;
        int j=-1,k=17;unsigned avail=0;
        for(int i=0;i<16;++i)if(chosen[i]<0){
            unsigned options=possible[i]&~used;int n=bit_count(options);
            if(n<k){j=i;k=n;avail=options;}
        }
        if(j<0){++solutions;answer=chosen;return;}
        for(int i=0;i<16&&solutions<=1;++i)if(avail&(1u<<i)){
            chosen[j]=i;solve(used|(1u<<i));chosen[j]=-1;
        }
    };
    solve(0);
    if(solutions!=1)throw std::runtime_error(solutions?"Opcode mapping is ambiguous":"Inconsistent opcode samples");
    std::array<L,4> r{};
    for(const auto&i:program)if(!apply(answer.at(i[0]),r,i[1],i[2],i[3]))throw std::runtime_error("Invalid register operand");
    std::cout<<r[0]<<'\n';
}
