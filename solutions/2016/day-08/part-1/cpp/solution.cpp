// 2016 Day 8 Part 1: Two-Factor Authentication
// Original story: https://adventofcode.com/2016/day/8
// Problem: Find number of lit screen pixels.
// Approach: Maintain Boolean matrix and implement rect plus modular row/column rotations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>
const std::map<std::string,char> glyphs{};

int main(int argc,char** argv) {
    constexpr int part=1;
    size_t w=50,h=6;
    bool raster=false;
    for(int i=1;i<argc;++i) {
        std::string key=argv[i];
        if((key=="--width"||key=="--height")&&i+1<argc) {
            std::string value=argv[++i];
            if(value.empty()||value.find_first_not_of("0123456789")!=std::string::npos) throw std::runtime_error("Invalid dimension");
            (key=="--width"?w:h)=std::stoull(value);
        } else if(key=="--raster") raster=true;
        else throw std::runtime_error("Unknown or incomplete option");
    }
    if(!w||!h) throw std::runtime_error("Screen dimensions must be positive");
    std::vector<std::string> screen(h,std::string(w,'.'));
    std::ifstream input("input.txt");
    if(!input) throw std::runtime_error("Could not open input.txt");
    const std::regex rect(R"(^rect (\d+)x(\d+)$)"), row(R"(^rotate row y=(\d+) by (\d+)$)"), column(R"(^rotate column x=(\d+) by (\d+)$)");
    for(std::string line;std::getline(input,line);) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty())continue;
        std::smatch m;
        if(std::regex_match(line,m,rect)) {
            const size_t x=std::stoull(m[1]),y=std::stoull(m[2]);
            if(x>w||y>h)throw std::runtime_error("Rectangle out of range");
            for(size_t j=0;j<y;++j) std::fill_n(screen[j].begin(),x,'#');
        } else if(std::regex_match(line,m,row)) {
            const size_t y=std::stoull(m[1]),n=std::stoull(m[2])%w;
            if(y>=h)throw std::runtime_error("Row out of range");
            std::rotate(screen[y].rbegin(),screen[y].rbegin()+n,screen[y].rend());
        } else if(std::regex_match(line,m,column)) {
            const size_t x=std::stoull(m[1]),n=std::stoull(m[2])%h;
            if(x>=w)throw std::runtime_error("Column out of range");
            std::string col;
            for(const auto& pixels:screen) col+=pixels[x];
            for(size_t y=0;y<h;++y) screen[(y+n)%h][x]=col[y];
        } else throw std::runtime_error("Invalid display command "+line);
    }
    if(part==1) {
        size_t lit=0;
        for(const auto& pixels:screen)lit+=std::count(pixels.begin(),pixels.end(),'#');
        std::cout<<lit<<'\n';
    } else {
        std::string result;
        bool valid=!raster&&h==6&&w%5==0;
        if(valid)for(size_t i=0;i<w;i+=5) {
            std::string glyph;
            for(const auto& pixels:screen) {
                if(pixels[i+4]=='#')valid=false;
                if(!glyph.empty())glyph+='\n';
                glyph+=pixels.substr(i,4);
            }
            if(!valid)break;
            if(glyph.find('#')==std::string::npos)continue;
            const auto it=glyphs.find(glyph);
            if(it==glyphs.end()){valid=false;break;}
            result+=it->second;
        }
        if(valid&&!result.empty())std::cout<<result<<'\n';
        else for(const auto& pixels:screen)std::cout<<pixels<<'\n';
    }
}
