// 2019 Day 16 Part 2: Flawed Frequency Transmission
// Original story: https://adventofcode.com/2019/day/16
// Problem: Decode at large repeated-signal offset.
// Approach: When offset lies in second half, use reverse cumulative sums modulo ten for each phase.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
using Signal=std::vector<int>;
Signal step(const Signal& s){
 std::size_t n=s.size();std::vector<long long> p(n+1);Signal out(n);
 for(std::size_t j=0;j<n;++j)p[j+1]=p[j]+s[j];
 for(std::size_t k=1;k<=n;++k){long long t=0;std::size_t j=k-1;while(j<n){t+=p[std::min(j+k,n)]-p[j];j+=2*k;if(j<n){t-=p[std::min(j+k,n)]-p[j];j+=2*k;}}out[k-1]=std::llabs(t)%10;}
 return out;
}
int main(int argc,char** argv){
 constexpr int part=2;std::map<std::string,long long> a;for(int i=1;i+1<argc;i+=2)a.emplace(argv[i],std::stoll(argv[i+1]));
 auto get=[&](const std::string& k,long long fallback){return a.count(k)?a.at(k):fallback;};
 std::ifstream f("input.txt");std::string t;f>>t;Signal base;for(char c:t)base.push_back(c-'0');Signal s=base;
 long long phases=get("--phases",100);std::size_t o=0;
 if(part==2){
 long long n=static_cast<long long>(base.size())*get("--repeat",10000),off=get("--offset",std::stoll(t.substr(0,7)));
 if(off<0||off>n-8)throw std::runtime_error("message offset is out of range");
 o=static_cast<std::size_t>(off);
 if(off>=n/2){s.resize(static_cast<std::size_t>(n-off));for(std::size_t i=0;i<s.size();++i)s[i]=base[(i+o)%base.size()];for(long long k=0;k<phases;++k){int sum=0;for(auto i=s.rbegin();i!=s.rend();++i){sum=(sum+*i)%10;*i=sum;}}for(unsigned i=0;i<8;++i)std::cout<<s[i];std::cout<<'\n';return 0;}
 s.resize(static_cast<std::size_t>(n));for(std::size_t i=0;i<s.size();++i)s[i]=base[i%base.size()];
 }
 for(long long k=0;k<phases;++k)s=step(s);
 for(std::size_t i=o;i<std::min(o+8,s.size());++i)std::cout<<s[i];
 std::cout<<'\n';
}
