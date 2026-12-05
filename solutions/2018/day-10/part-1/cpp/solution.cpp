// 2018 Day 10 Part 1: The Stars Align
// Original story: https://adventofcode.com/2018/day/10
// Problem: Find readable message of moving points.
// Approach: Evaluate bounding box area across time, locate minimum and render points.
// Provenance: third-party data from Justin Le (mstksg) (BSD-3-Clause); https://github.com/mstksg/advent-of-code-ocr/tree/e6bd7d3f02a6c7497c4947107effda93d9fd051b @ e6bd7d3f02a6c7497c4947107effda93d9fd051b; license notice in source
// Version: 26.5.1

// 6x10 OCR bitmap data adapted from Justin Le's advent-of-code-ocr, BSD-3-Clause.
// Pinned source: https://github.com/mstksg/advent-of-code-ocr/blob/e6bd7d3f02a6c7497c4947107effda93d9fd051b/src/Advent/OCR/LetterMap.hs
// Upstream credits the large letter measurements to usbpc. 8-high HI glyphs added for the public sample.
// 
// Copyright Author name here (c) 2020
// 
// All rights reserved.
// 
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
// 
//     * Redistributions of source code must retain the above copyright
//       notice, this list of conditions and the following disclaimer.
// 
//     * Redistributions in binary form must reproduce the above
//       copyright notice, this list of conditions and the following
//       disclaimer in the documentation and/or other materials provided
//       with the distribution.
// 
//     * Neither the name of Author name here nor the names of other
//       contributors may be used to endorse or promote products derived
//       from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using I=long long;
using Line=std::pair<I,I>;
static const std::map<std::string,char> FONT{{"..##../.#..#./#....#/#....#/#....#/######/#....#/#....#/#....#/#....#",'A'},{"#####./#....#/#....#/#....#/#####./#....#/#....#/#....#/#....#/#####.",'B'},{".####./#....#/#...../#...../#...../#...../#...../#...../#....#/.####.",'C'},{"######/#...../#...../#...../#####./#...../#...../#...../#...../######",'E'},{"######/#...../#...../#...../#####./#...../#...../#...../#...../#.....",'F'},{".####./#....#/#...../#...../#...../#..###/#....#/#....#/#...##/.###.#",'G'},{"#....#/#....#/#....#/#....#/######/#....#/#....#/#....#/#....#/#....#",'H'},{"...###/....#./....#./....#./....#./....#./....#./#...#./#...#./.###..",'J'},{"#....#/#...#./#..#../#.#.../##..../##..../#.#.../#..#../#...#./#....#",'K'},{"#...../#...../#...../#...../#...../#...../#...../#...../#...../######",'L'},{"#....#/##...#/##...#/#.#..#/#.#..#/#..#.#/#..#.#/#...##/#...##/#....#",'N'},{"#####./#....#/#....#/#....#/#####./#...../#...../#...../#...../#.....",'P'},{"#####./#....#/#....#/#....#/#####./#..#../#...#./#...#./#....#/#....#",'R'},{"#....#/#....#/.#..#./.#..#./..##../..##../.#..#./.#..#./#....#/#....#",'X'},{"######/.....#/.....#/....#./...#../..#.../.#..../#...../#...../######",'Z'},{"#...#/#...#/#...#/#####/#...#/#...#/#...#/#...#",'H'},{"###/.#./.#./.#./.#./.#./.#./###",'I'}};
struct Point{I x,y,sx,sy;};
I floor_div(I a,I b){return a/b-(a%b<0);}
struct Hull {
    std::vector<Line> lines;
    std::vector<I> starts;
    std::size_t i=0;
    void make(const std::vector<Line>& candidates){
        std::map<I,I> by_slope;
        for(const auto& [m,b]:candidates){
            auto [it,added]=by_slope.emplace(m,b);
            if(!added&&b>it->second) it->second=b;
        }
        for(const auto& [m,b]:by_slope){
            I start=0;
            while(!lines.empty()){
                auto [pm,pb]=lines.back();
                start=-floor_div(b-pb,m-pm);
                if(lines.size()==1||start>starts.back()) break;
                lines.pop_back();starts.pop_back();
            }
            if(!lines.empty()) starts.push_back(start);
            lines.emplace_back(m,b);
        }
    }
    Line at(I t) {
        while(i<starts.size()&&starts[i]<=t) ++i;
        return lines[i];
    }
};
int main(int argc,char**argv){
    constexpr int part=1;
    std::ifstream f("input.txt");
    std::string row;
    std::vector<Point> points;
    const std::regex re(R"(^\s*position=<\s*(-?\d+)\s*,\s*(-?\d+)\s*>\s*velocity=<\s*(-?\d+)\s*,\s*(-?\d+)\s*>\s*$)");
    std::vector<Line> candidates[4];
    while(std::getline(f,row)){
        if(row.find_first_not_of(" \t\r")==std::string::npos) continue;
        std::smatch m;
        if(!std::regex_match(row,m,re)) throw std::runtime_error("invalid position/velocity record");
        Point p{std::stoll(m[1]),std::stoll(m[2]),std::stoll(m[3]),std::stoll(m[4])};
        // These bounds keep divisions, intersections and vertex coefficients exact in
        // portable signed 64-bit arithmetic; all puzzle points fit comfortably.
        if(p.x<-1000000000LL||p.x>1000000000LL||p.y<-1000000000LL||p.y>1000000000LL||
           p.sx<-10000000LL||p.sx>10000000LL||p.sy<-10000000LL||p.sy>10000000LL)
            throw std::runtime_error("coordinate or velocity exceeds exact 64-bit bounds");
        candidates[0].emplace_back(p.sx,p.x);
        candidates[1].emplace_back(-p.sx,-p.x);
        candidates[2].emplace_back(p.sy,p.y);
        candidates[3].emplace_back(-p.sy,-p.y);
        points.push_back(p);
    }
    if(points.empty()) throw std::runtime_error("no lights");
    Hull env[4];
    std::set<I> split{0};
    for(int i=0;i<4;++i){
        env[i].make(candidates[i]);
        for(I t:env[i].starts) if(t>0) split.insert(t);
    }
    const std::vector<I> cuts(split.begin(),split.end());
    I best=std::numeric_limits<I>::max(),moment=0;
    for(std::size_t i=0;i<cuts.size();++i){
        const I lo=cuts[i];
        auto [a,b]=env[0].at(lo);auto [c,d]=env[1].at(lo);
        auto [e,k]=env[2].at(lo);auto [g,h]=env[3].at(lo);
        const I ax=a+c,bx=b+d+1,ay=e+g,by=k+h+1;
        std::vector<I> times{lo};
        if(i+1<cuts.size()){
            const I hi=cuts[i+1]-1,A=ax*ay;
            times.push_back(hi);
            if(A>0){
                const I v=floor_div(-(ax*by+ay*bx),2*A);
                times.push_back(std::clamp(v,lo,hi));
                times.push_back(std::clamp(v+1,lo,hi));
            }
        }
        for(I t:times){
            const I w=ax*t+bx,hh=ay*t+by;
            if(w>best/hh) continue;
            const I area=w*hh;
            if(area<best||(area==best&&t<moment)){best=area;moment=t;}
        }
    }
    if(part==2){std::cout<<moment<<'\n';return 0;}
    if(best>1000000) throw std::runtime_error("render too large");
    std::vector<std::pair<I,I>> lights;
    I x0=std::numeric_limits<I>::max(),y0=x0,x1=-x0,y1=-x0;
    for(const auto&p:points){
        I x=p.x+p.sx*moment, y=p.y+p.sy*moment;
        lights.emplace_back(x,y);
        x0=std::min(x0,x);x1=std::max(x1,x);y0=std::min(y0,y);y1=std::max(y1,y);
    }
    const I w=x1-x0+1,h=y1-y0+1;
    std::vector<std::string> grid(h,std::string(w,'.'));
    std::vector<bool> occupied(w);
    for(const auto& [x,y]:lights){grid[y-y0][x-x0]='#';occupied[x-x0]=true;}
    if(argc>1&&std::string(argv[1])=="--raster"){
        for(const auto&s:grid) std::cout<<s<<'\n';
        return 0;
    }
    std::string text;
    for(I a=0;a<w;){
        if(!occupied[a]){++a;continue;}
        I b=a+1;
        while(b<w&&occupied[b]) ++b;
        std::string glyph;
        for(const auto& s:grid){if(!glyph.empty()) glyph+='/';glyph+=s.substr(a,b-a);}
        auto i=FONT.find(glyph);
        if(i==FONT.end()) throw std::runtime_error("unknown glyph; use --raster to inspect the exact display");
        text+=i->second;a=b;
    }
    std::cout<<text<<'\n';
}
