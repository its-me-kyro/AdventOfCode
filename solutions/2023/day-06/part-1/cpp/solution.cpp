// 2023 Day 6 Part 1: Wait For It
// Original story: https://adventofcode.com/2023/day/6
// Problem: Multiply number of winning charge times per race.
// Approach: Solve integer inequality h*(T-h)>D with binary search boundaries.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
constexpr int PART=1;
using U=std::uint64_t;
U wins(U t,U d){
 auto beats=[=](U x){return x!=0&&x<t&&x>d/(t-x);};
 U l=0,r=t/2;if(!beats(r))return 0;
 while(l<r){U m=l+(r-l)/2;if(beats(m))r=m;else l=m+1;}
 return t-2*l+1;
}
std::vector<U> row(std::string s){
 auto i=s.find(':');if(i==std::string::npos)throw std::runtime_error("missing race header");
 std::istringstream in(s.substr(i+1));std::vector<U> out;std::string v,joined;
 while(in>>v){if(PART==1)out.push_back(std::stoull(v));else joined+=v;}
 if(PART==2)out.push_back(std::stoull(joined));
 return out;
}
int main(){
 std::ifstream in("input.txt");std::string a,b;std::getline(in,a);std::getline(in,b);
 auto t=row(a),d=row(b);if(t.empty()||t.size()!=d.size())throw std::runtime_error("invalid races");
 U r=1;for(std::size_t i=0;i<t.size();++i){U n=wins(t[i],d[i]);if(n&&r>std::numeric_limits<U>::max()/n)throw std::overflow_error("race product");r*=n;}
 std::cout<<r<<'\n';
}
