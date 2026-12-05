// 2021 Day 22 Part 2: Reactor Reboot
// Original story: https://adventofcode.com/2021/day/22
// Problem: Count active volume for full coordinates.
// Approach: Subtract intersections by splitting each existing cuboid into disjoint slabs; add new on cuboids and sum inclusive volumes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using Coord=std::int64_t;
using Span=std::pair<Coord,Coord>;
using Box=std::array<Span,3>;

// Unsigned base-1e9 limbs keep even full signed-coordinate volumes exact
// without compiler-specific integer extensions or additional libraries.
struct Big {
    static constexpr std::uint64_t base=1000000000;
    std::vector<std::uint64_t> digits;
    explicit Big(std::uint64_t n=0) {
        do {digits.push_back(n%base);n/=base;}while(n);
    }
    void add(const Big& b) {
        digits.resize(std::max(digits.size(),b.digits.size()));
        std::uint64_t carry=0;
        for(std::size_t i=0;i<digits.size();++i) {
            const auto s=digits[i]+(i<b.digits.size()?b.digits[i]:0)+carry;
            carry=s/base;digits[i]=s%base;
        }
        if(carry)digits.push_back(carry);
    }
    friend Big operator*(const Big& a,const Big& b) {
        Big r;r.digits.assign(a.digits.size()+b.digits.size(),0);
        for(std::size_t i=0;i<a.digits.size();++i) {
            std::uint64_t carry=0;
            for(std::size_t j=0;j<b.digits.size();++j) {
                const auto n=r.digits[i+j]+a.digits[i]*b.digits[j]+carry;
                r.digits[i+j]=n%base;carry=n/base;
            }
            r.digits[i+b.digits.size()]=carry;
        }
        while(r.digits.size()>1 && r.digits.back()==0) r.digits.pop_back();
        return r;
    }
    friend std::ostream& operator<<(std::ostream& out,const Big& value) {
        out<<value.digits.back();
        for(std::size_t i=value.digits.size()-1;i>0;--i)
            out<<std::setw(9)<<std::setfill('0')<<value.digits[i-1];
        return out;
    }
};
bool empty(const Box& box) {
    return std::any_of(box.begin(),box.end(),[](Span x){return x.first>x.second;});
}
void subtract(Box box,const Box& cutter,std::vector<Box>& output) {
    Box overlap{};
    for(int i=0;i<3;++i)
        overlap[i]={std::max(box[i].first,cutter[i].first),std::min(box[i].second,cutter[i].second)};
    if (empty(overlap)) {output.push_back(box);return;}
    for(int i=0;i<3;++i) {
        const auto [a,b]=overlap[i];
        if (box[i].first<a) {
            Box piece=box;piece[i].second=a-1;output.push_back(piece);
        }
        if (b<box[i].second) {
            Box piece=box;piece[i].first=b+1;output.push_back(piece);
        }
        box[i]={a,b};
    }
}
Big volume(const Box& box) {
    Big v(1);
    for(auto [a,b]:box) {
        // For a <= b the unsigned difference is exact, even across zero.
        Big span(static_cast<std::uint64_t>(b)-static_cast<std::uint64_t>(a));
        span.add(Big(1));
        v=v*span;
    }
    return v;
}
int main() {
    std::ifstream input("input.txt");
    if(!input) throw std::runtime_error("no input.txt");
    const std::regex syntax(R"((on|off) x=(-?[0-9]+)\.\.(-?[0-9]+),y=(-?[0-9]+)\.\.(-?[0-9]+),z=(-?[0-9]+)\.\.(-?[0-9]+))");
    std::vector<Box> on;
    std::string line;
    while(std::getline(input,line)) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(line.empty())continue;
        std::smatch match;
        if(!std::regex_match(line,match,syntax))throw std::runtime_error("invalid reactor instruction");
        Box box{};
        for(int i=0;i<3;++i)box[i]={std::stoll(match[2+2*i]),std::stoll(match[3+2*i])};
        if(empty(box))throw std::runtime_error("reversed interval");
        if constexpr(2==1) {
            for(auto& [a,b]:box){a=std::max<Coord>(a,-50);b=std::min<Coord>(b,50);}
            if(empty(box))continue;
        }
        std::vector<Box> next;
        for(const auto& current:on) subtract(current,box,next);
        if(match[1]=="on")next.push_back(box);
        on.swap(next);
    }
    Big result;
    for(const auto& b:on)result.add(volume(b));
    std::cout << result << '\n';
}
