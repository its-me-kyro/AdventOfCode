// 2017 Day 16 Part 2: Permutation Promenade
// Original story: https://adventofcode.com/2017/day/16
// Problem: Dance one billion times.
// Approach: Detect arrangement cycle or exponentiate commuting position and label permutations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
std::vector<int> identity(int n){std::vector<int> x(n);std::iota(x.begin(),x.end(),0);return x;}
std::vector<int> compose(const std::vector<int>& a,const std::vector<int>& b){
 std::vector<int> z(b.size());for(std::size_t i=0;i<b.size();++i)z[i]=a[b[i]];return z;
}
std::vector<int> power(std::vector<int> p,long long k){
 auto z=identity(static_cast<int>(p.size()));
 while(k){if(k&1)z=compose(z,p);p=compose(p,p);k/=2;}
 return z;
}
int main(int argc,char** argv){
 int n=16;long long k=PART==1?1:1000000000;
 for(int i=1;i+1<argc;++i){
   std::string op=argv[i];if(op=="--size")n=std::stoi(argv[++i]);else if(op=="--rounds")k=std::stoll(argv[++i]);
 }
 std::ifstream in("input.txt");std::string m;auto p=identity(n), l=identity(n);
 while(std::getline(in,m,',')){
  while(!m.empty()&&(m.back()=='\n'||m.back()=='\r'))m.pop_back();
  if(m.empty())continue;
  if(m[0]=='s'){int a=std::stoi(m.substr(1))%n;std::rotate(p.begin(),p.end()-a,p.end());}
  else if(m[0]=='x'){auto slash=m.find('/');int a=std::stoi(m.substr(1,slash-1)),b=std::stoi(m.substr(slash+1));std::swap(p[a],p[b]);}
  else {int a=m[1]-'a',b=m[3]-'a';for(auto& i:l){if(i==a)i=b;else if(i==b)i=a;}}
 }
 p=power(p,k);l=power(l,k);
 for(int i:p)std::cout<<static_cast<char>('a'+l[i]);
 std::cout<<'\n';
}
