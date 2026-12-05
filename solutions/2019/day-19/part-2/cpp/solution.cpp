// 2019 Day 19 Part 2: Tractor Beam
// Original story: https://adventofcode.com/2019/day/19
// Problem: Find top-left of 100x100 fitting square.
// Approach: Track monotone beam edges by row; test opposite corner and validate fit.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using I=std::int64_t;
std::vector<I> load_program(){
    std::ifstream in("input.txt");
    std::vector<I> code;std::string s;
    while(std::getline(in,s,','))code.push_back(std::stoll(s));
    return code;
}
std::vector<I> run(const std::vector<I>& code,const std::vector<I>& input={}){
    std::unordered_map<I,I> mem;
    for(std::size_t k=0;k<code.size();++k)mem[static_cast<I>(k)]=code[k];
    auto get=[&](I p){
        if(p<0)throw std::runtime_error("Negative memory address");
        auto it=mem.find(p);return it==mem.end()?I{0}:it->second;
    };
    auto put=[&](I p,I v){if(p<0)throw std::runtime_error("Negative memory address");mem[p]=v;};
    I ip=0,base=0;std::size_t used=0;std::vector<I> out;
    for(;;){
        const I word=get(ip),op=word%100;
        auto address=[&](int k,bool dest=false){
            const I m=(word/(k==1?100:k==2?1000:10000))%10,v=get(ip+k);
            if(m==0)return v;
            if(m==2)return base+v;
            if(m==1&&!dest)return ip+k;
            throw std::runtime_error("Invalid parameter mode");
        };
        auto a=[&]{return get(address(1));};auto b=[&]{return get(address(2));};
        switch(op){
            case 99:return out;
            case 1:put(address(3,true),a()+b());ip+=4;break;
            case 2:put(address(3,true),a()*b());ip+=4;break;
            case 3:if(used>=input.size())throw std::runtime_error("Missing Intcode input");put(address(1,true),input[used++]);ip+=2;break;
            case 4:out.push_back(a());ip+=2;break;
            case 5:ip=a()!=0?b():ip+3;break;
            case 6:ip=a()==0?b():ip+3;break;
            case 7:put(address(3,true),a()<b());ip+=4;break;
            case 8:put(address(3,true),a()==b());ip+=4;break;
            case 9:base+=a();ip+=2;break;
            default:throw std::runtime_error("Invalid Intcode opcode");
        }
    }
}
std::vector<I> ascii(const std::string& s){return std::vector<I>(s.begin(),s.end());}

int main(int argc,char** argv){
    I n=100,scan=50;
    for(int i=1;i<argc;i+=2){
        if(i+1>=argc)throw std::runtime_error("Missing option value");
        const std::string k=argv[i];
        I v=std::stoll(argv[i+1]);
        if(v<1)throw std::runtime_error("Positive size required");
        if(k=="--size")n=v;else if(k=="--scan")scan=v;
        else throw std::runtime_error("Unknown option");
    }
    const auto code=load_program();
    auto affected=[&](I x,I y){
        const auto out=run(code,{x,y});
        if(out.size()!=1||(out[0]!=0&&out[0]!=1))throw std::runtime_error("Wrong beam response");
        return out[0];
    };
    if(PART==1){
        I total=0;
        for(I y=0;y<scan;++y)for(I x=0;x<scan;++x)total+=affected(x,y);
        std::cout<<total<<'\n';
    }else{
        I x=0;
        for(I y=n-1;;++y){
            // Check bottom left and top right in the monotone contiguous band.
            while(!affected(x,y))++x;
            if(affected(x+n-1,y-n+1)){std::cout<<10000*x+y-n+1<<'\n';break;}
        }
    }
}
