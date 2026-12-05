// 2021 Day 13 Part 1: Transparent Origami
// Original story: https://adventofcode.com/2021/day/13
// Problem: Count dots after first fold.
// Approach: Reflect points beyond fold coordinate and deduplicate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

int main(int argc,char** argv){
    constexpr int part=1;
    const std::map<std::string,char> glyphs={};
    bool raster=false;
    for(int i=1;i<argc;++i){
        if(std::string(argv[i])!="--raster")throw std::runtime_error("Unknown option");
        raster=true;
    }
    std::ifstream f("input.txt");
    if(!f)throw std::runtime_error("Cannot open input.txt");
    std::set<std::pair<long long,long long>> points;
    std::vector<std::pair<char,long long>> folds;
    const std::regex point("([0-9]+),([0-9]+)"),fold("fold along ([xy])=([0-9]+)");
    for(std::string s;std::getline(f,s);){
        if(!s.empty()&&s.back()=='\r')s.pop_back();
        if(s.empty())continue;
        std::smatch m;
        if(std::regex_match(s,m,point))points.emplace(std::stoll(m[1]),std::stoll(m[2]));
        else if(std::regex_match(s,m,fold))folds.emplace_back(m[1].str()[0],std::stoll(m[2]));
        else throw std::runtime_error("Invalid point or fold");
    }
    for(const auto& [axis,k]:folds){
        std::set<std::pair<long long,long long>> next;
        for(auto [x,y]:points){
            if(axis=='x'&&x>k)x=k-(x-k);
            if(axis=='y'&&y>k)y=k-(y-k);
            next.emplace(x,y);
        }
        points=std::move(next);
        if(part==1)break;
    }
    if(part==1){std::cout<<points.size()<<'\n';return 0;}
    if(points.empty()){std::cout<<'\n';return 0;}
    auto [x0,y0]=*points.begin();
    auto x1=x0,y1=y0;
    for(const auto& [x,y]:points){
        x0=std::min(x0,x);x1=std::max(x1,x);
        y0=std::min(y0,y);y1=std::max(y1,y);
    }
    // Check each axis before subtracting signed coordinates; bound hostile raster output.
    const auto width=static_cast<unsigned long long>(x1)-static_cast<unsigned long long>(x0);
    const auto height=static_cast<unsigned long long>(y1)-static_cast<unsigned long long>(y0);
    if(width>=10000000||height>=10000000||(width+1)*(height+1)>10000000)
        throw std::runtime_error("Raster too large");
    std::vector<std::string> rows(height+1,std::string(width+1,'.'));
    for(const auto& [x,y]:points)rows[static_cast<std::size_t>(y-y0)][static_cast<std::size_t>(x-x0)]='#';
    std::string letters;
    if(rows.size()==6&&!raster){
        auto start=std::string::npos;
        for(std::size_t x=0;x<=rows[0].size();++x){
            if(x<rows[0].size()&&std::any_of(rows.begin(),rows.end(),[&](const auto& r){return r[x]=='#';})){
                if(start==std::string::npos)start=x;
            }else if(start!=std::string::npos){
                std::string s;
                for(const auto& row:rows){if(!s.empty())s+='\n';s+=row.substr(start,x-start);}
                const auto g=glyphs.find(s);
                if(g==glyphs.end()){letters.clear();break;}
                letters+=g->second;start=std::string::npos;
            }
        }
    }
    if(!letters.empty())std::cout<<letters<<'\n';
    else for(const auto& row:rows)std::cout<<row<<'\n';
}
