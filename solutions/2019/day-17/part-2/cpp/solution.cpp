// 2019 Day 17 Part 2: Set and Forget
// Original story: https://adventofcode.com/2019/day/17
// Problem: Collect dust after movement program.
// Approach: Trace route, backtrack compression into main and A/B/C routines with length limits, feed VM.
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

using Point=std::pair<int,int>;
const std::array<Point,4> dirs{{{0,-1},{1,0},{0,1},{-1,0}}};
Point move(Point p,int d){return {p.first+dirs[d].first,p.second+dirs[d].second};}
#include <tuple>
std::string join(const std::vector<std::string>& tokens){
    std::string s;for(const auto& t:tokens){if(!s.empty())s+=',';s+=t;}return s;
}
using Route=std::vector<std::string>;
struct Program{
    Route main;
    std::vector<Route> functions;
};
bool compress(const Route& path,std::size_t i,Program& p){
    if(i==path.size())return true;
    if(p.main.size()==10)return false;
    for(std::size_t k=0;k<p.functions.size();++k){
        const auto& f=p.functions[k];
        if(i+f.size()<=path.size()&&std::equal(f.begin(),f.end(),path.begin()+i)){
            const auto len=f.size();
            p.main.emplace_back(1,"ABC"[k]);
            if(compress(path,i+len,p))return true;
            p.main.pop_back();
        }
    }
    if(p.functions.size()<3){
        const auto name="ABC"[p.functions.size()];
        for(std::size_t j=i+1;j<=path.size();++j){
            Route f(path.begin()+i,path.begin()+j);
            if(join(f).size()>20)break;
            p.functions.push_back(f);p.main.emplace_back(1,name);
            if(compress(path,j,p))return true;
            p.main.pop_back();p.functions.pop_back();
        }
    }
    return false;
}
bool search(const std::set<Point>& grid,Point p,int d,const std::set<Point>& seen,Route& path,Program& result){
    if(seen.size()==grid.size()&&!path.empty()&&compress(path,0,result))return true;
    if(path.size()==50)return false;
    for(int side:{3,1}){
        int next=(d+side)%4,length=0;
        std::set<Point> touched=seen;
        auto q=p;
        std::vector<std::tuple<Point,int,std::set<Point>>> choices;
        while(grid.count(move(q,next))){
            q=move(q,next);++length;touched.insert(q);
            if(touched.size()==grid.size()||grid.count(move(q,(next+1)%4))||grid.count(move(q,(next+3)%4)))
                choices.emplace_back(q,length,touched);
        }
        for(auto it=choices.rbegin();it!=choices.rend();++it){
            const auto& [v,n,t]=*it;
            path.push_back((side==3?"L,":"R,")+std::to_string(n));
            if(search(grid,v,next,t,path,result))return true;
            path.pop_back();
        }
    }
    return false;
}
int main(){
    auto code=load_program();std::string picture;
    for(I n:run(code))picture.push_back(static_cast<char>(n));
    std::set<Point> floor;std::istringstream rows(picture);std::string row;
    Point start{};int dir=-1,y=0;
    while(std::getline(rows,row)){
        for(int x=0;x<static_cast<int>(row.size());++x){
            auto k=std::string("^>v<").find(row[x]);
            if(k!=std::string::npos){start={x,y};dir=static_cast<int>(k);}
            if(row[x]=='#'||k!=std::string::npos)floor.emplace(x,y);
        }
        ++y;
    }
    if(PART==1){
        I answer=0;
        for(auto p:floor){
            bool valid=true;
            for(int i=0;i<4;++i)valid=valid&&floor.count(move(p,i));
            if(valid)answer+=static_cast<I>(p.first)*p.second;
        }
        std::cout<<answer<<'\n';
    }else{
        Program plan;Route path;
        if(dir<0||!search(floor,start,dir,{start},path,plan))
            throw std::runtime_error("No compressible scaffold traversal");
        while(plan.functions.size()<3)plan.functions.push_back(plan.functions.front());
        std::string commands=join(plan.main)+"\n";
        for(const auto& f:plan.functions)commands+=join(f)+"\n";
        commands+="n\n";code.at(0)=2;
        const auto out=run(code,ascii(commands));
        if(out.empty()||out.back()<=255)throw std::runtime_error("Vacuum robot did not report dust");
        std::cout<<out.back()<<'\n';
    }
}
