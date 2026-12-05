// 2019 Day 8 Part 2: Space Image Format
// Original story: https://adventofcode.com/2019/day/8
// Problem: Decode image.
// Approach: For each pixel take first nontransparent layer value, then render.
// Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
// Version: 26.5.1

// Glyph data only: Benjamin Soyka, advent-of-code-ocr
// https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
// MIT License
//
// Copyright (c) 2020, 2025 Benjamin Soyka
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the "Software"), to deal in
// the Software without restriction, including without limitation the rights to
// use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
// the Software, and to permit persons to whom the Software is furnished to do so,
// subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
#include <map>
#include <string>
constexpr bool decode_image=true;
const std::map<std::string,char> glyphs={{".##.\n#..#\n#..#\n####\n#..#\n#..#",'A'},{"###.\n#..#\n###.\n#..#\n#..#\n###.",'B'},{".##.\n#..#\n#...\n#...\n#..#\n.##.",'C'},{"####\n#...\n###.\n#...\n#...\n####",'E'},{"####\n#...\n###.\n#...\n#...\n#...",'F'},{".##.\n#..#\n#...\n#.##\n#..#\n.###",'G'},{"#..#\n#..#\n####\n#..#\n#..#\n#..#",'H'},{".###\n..#.\n..#.\n..#.\n..#.\n.###",'I'},{"..##\n...#\n...#\n...#\n#..#\n.##.",'J'},{"#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#",'K'},{"#...\n#...\n#...\n#...\n#...\n####",'L'},{".##.\n#..#\n#..#\n#..#\n#..#\n.##.",'O'},{"###.\n#..#\n#..#\n###.\n#...\n#...",'P'},{"###.\n#..#\n#..#\n###.\n#.#.\n#..#",'R'},{".###\n#...\n#...\n.##.\n...#\n###.",'S'},{"#..#\n#..#\n#..#\n#..#\n#..#\n.##.",'U'},{"#...\n#...\n.#.#\n..#.\n..#.\n..#.",'Y'},{"####\n...#\n..#.\n.#..\n#...\n####",'Z'}};
#include <array>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
int main(int argc,char** argv) {
    std::size_t w=25,h=6;
    bool raster=false;
    for(int i=1;i<argc;++i){
        const std::string opt=argv[i];
        if(opt=="--raster"){raster=true;continue;}
        if((opt!="--width"&&opt!="--height")||i+1>=argc) throw std::runtime_error("invalid image option");
        const auto n=std::stoll(argv[++i]);
        if(n<1)throw std::runtime_error("image dimensions must be positive");
        if(opt=="--width")w=n;else h=n;
    }
    if(w>std::numeric_limits<std::size_t>::max()/h)throw std::runtime_error("image size overflow");
    const std::size_t area=w*h;
    std::ifstream in("input.txt");
    if(!in)throw std::runtime_error("cannot read input.txt");
    std::string raw;
    for(char c;in.get(c);) {
        if(std::isspace(static_cast<unsigned char>(c)))continue;
        if(c<'0'||c>'9')throw std::runtime_error("invalid image digit");
        raw+=c;
    }
    if(raw.empty()||raw.size()%area)throw std::runtime_error("invalid image layers");
    if(!decode_image){
        std::size_t minimum=area+1,result=0;
        for(std::size_t i=0;i<raw.size();i+=area){
            std::array<std::size_t,10> counts{};
            for(std::size_t j=i;j<i+area;++j)++counts[raw[j]-'0'];
            if(counts[0]<minimum){minimum=counts[0];result=counts[1]*counts[2];}
        }
        std::cout<<result<<'\n';return 0;
    }
    std::string pixels(area,'2');
    for(std::size_t i=0;i<raw.size();++i){
        if(raw[i]>'2')throw std::runtime_error("invalid color");
        if(pixels[i%area]=='2')pixels[i%area]=raw[i];
    }
    std::vector<std::string> rows(h,std::string(w,'.'));
    for(std::size_t i=0;i<area;++i)if(pixels[i]=='1')rows[i/w][i%w]='#';
    if(!raster&&h==6&&w%5==0){
        bool known=true;
        std::string answer;
        for(std::size_t i=0;i<w;i+=5){
            std::string glyph;
            for(const auto& row:rows){
                if(row[i+4]=='#')known=false;
                if(!glyph.empty())glyph+='\n';
                glyph+=row.substr(i,4);
            }
            if(glyph.find('#')==std::string::npos)continue;
            const auto found=glyphs.find(glyph);
            if(found==glyphs.end()){known=false;break;}
            answer+=found->second;
        }
        if(known&&!answer.empty()){std::cout<<answer<<'\n';return 0;}
    }
    for(const auto& row:rows)std::cout<<row<<'\n';
}
