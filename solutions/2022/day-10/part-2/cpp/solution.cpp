// 2022 Day 10 Part 2: Cathode-Ray Tube
// Original story: https://adventofcode.com/2022/day/10
// Problem: Draw CRT display.
// Approach: For each cycle light pixel when column is within one of X; render 40-wide rows.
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

#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
constexpr int part = 2;
const std::map<std::string, char> glyphs = {{".##.\n#..#\n#..#\n####\n#..#\n#..#", 'A'},{"###.\n#..#\n###.\n#..#\n#..#\n###.", 'B'},{".##.\n#..#\n#...\n#...\n#..#\n.##.", 'C'},{"####\n#...\n###.\n#...\n#...\n####", 'E'},{"####\n#...\n###.\n#...\n#...\n#...", 'F'},{".##.\n#..#\n#...\n#.##\n#..#\n.###", 'G'},{"#..#\n#..#\n####\n#..#\n#..#\n#..#", 'H'},{"###\n.#.\n.#.\n.#.\n.#.\n###", 'I'},{"..##\n...#\n...#\n...#\n#..#\n.##.", 'J'},{"#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#", 'K'},{"#...\n#...\n#...\n#...\n#...\n####", 'L'},{".##.\n#..#\n#..#\n#..#\n#..#\n.##.", 'O'},{"###.\n#..#\n#..#\n###.\n#...\n#...", 'P'},{"###.\n#..#\n#..#\n###.\n#.#.\n#..#", 'R'},{".###\n#...\n#...\n.##.\n...#\n###.", 'S'},{"#..#\n#..#\n#..#\n#..#\n#..#\n.##.", 'U'},{"#...\n#...\n.#.#\n..#.\n..#.\n..#.", 'Y'},{"####\n...#\n..#.\n.#..\n#...\n####", 'Z'}};
long long add_checked(long long a,long long b) {
    if ((b>0 && a>std::numeric_limits<long long>::max()-b) ||
        (b<0 && a<std::numeric_limits<long long>::min()-b))
        throw std::overflow_error("register or signal overflow");
    return a+b;
}
int main(int argc,char** argv) {
    bool raster=false;for(int i=1;i<argc;++i)if(std::string(argv[i])=="--raster")raster=true;
    std::ifstream input("input.txt");if(!input)throw std::runtime_error("missing input.txt");
    long long x=1,signal=0; int cycle=0; std::string line,dots;
    while(std::getline(input,line)) {
        std::istringstream s(line);std::string op,extra; long long change=0;int ticks=1;
        if(!(s>>op))throw std::runtime_error("blank instruction");
        if(op=="addx"){ticks=2;if(!(s>>change))throw std::runtime_error("invalid operand");}
        else if(op!="noop")throw std::runtime_error("invalid opcode");
        if(s>>extra)throw std::runtime_error("extra operand");
        for(int i=0;i<ticks;++i) {
            int pos=cycle%40;
            if(part==2 && cycle<240)dots+=x>=pos-1 && x<=pos+1 ? '#' : '.';
            if(cycle==std::numeric_limits<int>::max())throw std::overflow_error("cycle count");
            ++cycle;
            if(cycle<=220 && cycle%40==20) {
                if(x>std::numeric_limits<long long>::max()/cycle || x<std::numeric_limits<long long>::min()/cycle)
                    throw std::overflow_error("signal product");
                signal=add_checked(signal,x*cycle);
            }
        }
        x=add_checked(x,change);
    }
    if(part==1){std::cout<<signal<<'\n';return 0;}
    std::vector<std::string> rows;
    for(std::size_t i=0;i<dots.size();i+=40)rows.push_back(dots.substr(i,40));
    std::string letters;
    if(dots.size()==240 && !raster) {
        int start=-1;
        for(int c=0;c<=40;++c) {
            bool lit=false;if(c<40)for(const auto& row:rows)lit|=row[c]=='#';
            if(lit && start<0)start=c;
            if(!lit && start>=0) {
                std::string pattern;
                for(const auto& row:rows){if(!pattern.empty())pattern+='\n';pattern+=row.substr(start,c-start);}
                auto it=glyphs.find(pattern);
                if(it==glyphs.end()){letters.clear();break;}
                letters+=it->second;start=-1;
            }
        }
    }
    if(!letters.empty())std::cout<<letters<<'\n';
    else for(const auto& row:rows)std::cout<<row<<'\n';
}
