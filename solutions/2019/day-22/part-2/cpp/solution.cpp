// 2019 Day 22 Part 2: Slam Shuffle
// Original story: https://adventofcode.com/2019/day/22
// Problem: Find card at position 2020 after many shuffles.
// Approach: Exponentiate affine transform via binary composition and invert modulo large prime.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

using U=std::uint64_t;
using F=std::pair<U,U>;

// Inputs of add are reduced. This form cannot overflow even at UINT64_MAX.
U add(U a,U b,U n){return a>=n-b?a-(n-b):a+b;}
U sub(U a,U b,U n){return a>=b?a-b:n-(b-a);}
U mul(U a,U b,U n){
 U z=0;
 for(;b;b>>=1,a=add(a,a,n)) if(b&1) z=add(z,a,n);
 return z;
}
F combine(F f,F g,U n){return {mul(f.first,g.first,n),add(mul(f.first,g.second,n),f.second,n)};}
F power(F f,U k,U n){
 F out{1,0};
 for(;k;k>>=1,f=combine(f,f,n))if(k&1)out=combine(f,out,n);
 return out;
}
// Extended Euclid, with the coefficient maintained modulo n.
U inverse(U a,U n){
 U b=n,x=1,y=0;
 while(b){const U q=a/b,r=a%b,z=sub(x,mul(q%n,y,n),n);a=b;b=r;x=y;y=z;}
 if(a!=1)throw std::invalid_argument("not invertible");
 return x;
}
U unsigned_number(const std::string& s){
 if(s.empty()||s.find_first_not_of("0123456789")!=std::string::npos)
  throw std::invalid_argument("expected unsigned decimal");
 return std::stoull(s);
}
U signed_residue(std::string s,U n){
 bool negative=!s.empty()&&s.front()=='-';
 if(negative||(!s.empty()&&s.front()=='+'))s.erase(0,1);
 const U residue=unsigned_number(s)%n;
 return negative&&residue?n-residue:residue;
}
int main(int argc,char** argv){
 U n=PART==1?10007ULL:119315717514047ULL,k=PART==1?1ULL:101741582076661ULL,q=PART==1?2019ULL:2020ULL;
 for(int i=1;i<argc;i+=2){
  if(i+1>=argc)throw std::invalid_argument("missing argument");
  const std::string a=argv[i];const U v=unsigned_number(argv[i+1]);
  if(a=="--size")n=v;else if(a=="--rounds")k=v;else if(a=="--query")q=v;else throw std::invalid_argument("unknown argument");
 }
 if(n<2||q>=n)throw std::invalid_argument("invalid parameters");
 std::ifstream in("input.txt");if(!in)throw std::runtime_error("missing input.txt");
 F f{1,0};std::string line;
 while(std::getline(in,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  if(line.empty())continue;
  F g;
  if(line=="deal into new stack")g={n-1,n-1};
  else if(line.rfind("cut ",0)==0)g={1,sub(0,signed_residue(line.substr(4),n),n)};
  else if(line.rfind("deal with increment ",0)==0)g={signed_residue(line.substr(20),n),0};
  else throw std::invalid_argument("unrecognized shuffle");
  f=combine(g,f,n);
 }
 const auto [m,b]=power(f,k,n);
 std::cout<<(PART==1?add(mul(m,q,n),b,n):mul(sub(q,b,n),inverse(m,n),n))<<'\n';
}
