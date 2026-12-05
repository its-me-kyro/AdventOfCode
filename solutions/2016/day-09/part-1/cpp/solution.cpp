// 2016 Day 9 Part 1: Explosives in Cyberspace
// Original story: https://adventofcode.com/2016/day/9
// Problem: Find decompressed length without recursion.
// Approach: Parse marker lengths and repetition counts; add A*B and skip consumed bytes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
struct BigNat {
    static constexpr std::uint64_t base=1000000000;
    std::vector<std::uint32_t> words;
    explicit BigNat(size_t n=0) {
        do { words.push_back(n%base); n/=base; } while(n);
    }
    explicit BigNat(const std::string& text) : words{} {
        for(size_t hi=text.size();hi;) {
            size_t lo=hi>9?hi-9:0;
            words.push_back(std::stoul(text.substr(lo,hi-lo)));
            hi=lo;
        }
        trim();
    }
    void trim() { while(words.size()>1 && words.back()==0) words.pop_back(); }
    void operator+=(const BigNat& b) {
        words.resize(std::max(words.size(),b.words.size()));
        std::uint64_t carry=0;
        for(size_t i=0;i<words.size();++i) {
            carry+=words[i]+(i<b.words.size()?std::uint64_t(b.words[i]):0);
            words[i]=carry%base;
            carry/=base;
        }
        if(carry) words.push_back(carry);
    }
    BigNat operator*(const BigNat& b) const {
        BigNat out;
        out.words.resize(words.size()+b.words.size(),0);
        for(size_t i=0;i<words.size();++i) {
            std::uint64_t carry=0;
            for(size_t j=0;j<b.words.size();++j) {
                carry+=out.words[i+j]+std::uint64_t(words[i])*b.words[j];
                out.words[i+j]=carry%base;
                carry/=base;
            }
            out.words[i+b.words.size()]=carry;
        }
        out.trim();
        return out;
    }
    void print() const {
        std::cout<<words.back();
        for(size_t i=words.size()-1;i>0;--i) std::cout<<std::setw(9)<<std::setfill('0')<<words[i-1];
        std::cout<<'\n';
    }
};
struct Frame { size_t end; BigNat factor,total; };
bool digit(char c) { return c>='0' && c<='9'; }
int main() {
    constexpr int part=1;
    std::ifstream input("input.txt");
    if(!input) throw std::runtime_error("Could not open input.txt");
    std::string s;
    for(char c;input.get(c);) if(!std::isspace(static_cast<unsigned char>(c))) s+=c;
    std::vector<Frame> stack{{s.size(),BigNat(1),BigNat()}};
    size_t i=0;
    for(;;) {
        Frame& current=stack.back();
        if(i==current.end) {
            if(stack.size()==1) {current.total.print();break;}
            auto gain=current.total*current.factor;
            stack.pop_back();
            stack.back().total+=gain;
        } else if(s[i]=='(') {
            const size_t end=current.end;
            size_t x=++i;
            while(x<end && digit(s[x])) ++x;
            if(x==i || x==end || s[x]!='x') throw std::runtime_error("Invalid repetition marker");
            size_t close=x+1;
            while(close<end && digit(s[close])) ++close;
            if(close==x+1 || close==end || s[close]!=')') throw std::runtime_error("Invalid repetition marker");
            size_t length=0, bound=end-(close+1);
            for(size_t j=i;j<x;++j) {
                size_t d=s[j]-'0';
                if(d>bound || length>(bound-d)/10) throw std::runtime_error("Marker crosses the enclosing range");
                length=10*length+d;
            }
            BigNat factor(s.substr(x+1,close-x-1));
            i=close+1;
            if(part==1) {
                current.total+=BigNat(length)*factor;
                i+=length;
            } else stack.push_back({i+length,factor,BigNat()});
        } else {
            const size_t next=std::min(s.find('(',i),current.end);
            current.total+=BigNat(next-i);
            i=next;
        }
    }
}
