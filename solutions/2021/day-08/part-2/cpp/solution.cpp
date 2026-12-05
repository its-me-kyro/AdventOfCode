// 2021 Day 8 Part 2: Seven Segment Search
// Original story: https://adventofcode.com/2021/day/8
// Problem: Decode all outputs.
// Approach: Deduce patterns by set inclusion among lengths five/six and known digits, then translate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

unsigned mask(const std::string& s) {
    unsigned m=0;
    for(char c:s) {
        if(c<'a'||c>'g'||(m&(1u<<(c-'a')))) throw std::runtime_error("Malformed segment token");
        m|=1u<<(c-'a');
    }
    return m;
}
int size(unsigned n){int r=0;for(;n;n&=n-1)++r;return r;}
bool sub(unsigned a,unsigned b){return (a&b)==a;}
std::vector<unsigned> parse(const std::string& line) {
    std::istringstream stream(line);
    std::vector<unsigned> a;
    std::string tok;
    while(stream>>tok) a.push_back(mask(tok));
    return a;
}
int main() {
    std::ifstream in("input.txt");
    std::string line;
    long long total=0;
    const std::array<std::string,10> digit={"abcefg","cf","acdeg","acdfg","bcdf","abdfg","abdefg","acf","abcdefg","abcdfg"};
    while(std::getline(in,line)) {
        if(line.find_first_not_of(" \t\r")==std::string::npos) continue;
        const auto pos=line.find('|');
        if(pos==std::string::npos||line.find('|',pos+1)!=std::string::npos) throw std::runtime_error("Malformed display");
        const auto left=parse(line.substr(0,pos)), right=parse(line.substr(pos+1));
        if(PART==1) {
            for(auto p:right) {auto n=size(p);total+=(n==2||n==3||n==4||n==7);}
            continue;
        }
        const std::set<unsigned> patterns(left.begin(),left.end());
        if(left.size()!=10||patterns.size()!=10||right.size()!=4) throw std::runtime_error("Expected ten distinct patterns and four outputs");
        std::array<unsigned,10> d{};
        const auto one=[&](auto pred){
            unsigned found=0;
            for(auto p:left) if(pred(p)) {
                if(found) throw std::runtime_error("Ambiguous digit patterns");
                found=p;
            }
            if(!found) throw std::runtime_error("Missing digit pattern");
            return found;
        };
        d[1]=one([](auto p){return size(p)==2;});
        d[7]=one([](auto p){return size(p)==3;});
        d[4]=one([](auto p){return size(p)==4;});
        d[8]=one([](auto p){return size(p)==7;});
        d[9]=one([&](auto p){return size(p)==6&&sub(d[4],p);});
        d[0]=one([&](auto p){return size(p)==6&&p!=d[9]&&sub(d[1],p);});
        d[6]=one([&](auto p){return size(p)==6&&p!=d[9]&&p!=d[0];});
        d[3]=one([&](auto p){return size(p)==5&&sub(d[1],p);});
        d[5]=one([&](auto p){return size(p)==5&&p!=d[3]&&sub(p,d[6]);});
        d[2]=one([&](auto p){return size(p)==5&&p!=d[3]&&p!=d[5];});
        std::set<unsigned> scrambled_signatures, canonical_signatures;
        for(unsigned i=0;i<7;++i) {
            unsigned x=0,y=0;
            for(unsigned j=0;j<10;++j) {
                if(d[j]&(1u<<i))x|=1u<<j;
                if(mask(digit[j])&(1u<<i))y|=1u<<j;
            }
            scrambled_signatures.insert(x);canonical_signatures.insert(y);
        }
        if(scrambled_signatures.size()!=7||scrambled_signatures!=canonical_signatures)
            throw std::runtime_error("Invalid wiring");
        int answer=0;
        for(auto p:right) {
            auto i=std::find(d.begin(),d.end(),p);
            if(i==d.end()) throw std::runtime_error("Unknown output digit");
            answer=answer*10+static_cast<int>(i-d.begin());
        }
        total+=answer;
    }
    std::cout<<total<<'\n';
}
