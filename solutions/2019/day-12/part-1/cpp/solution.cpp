// 2019 Day 12 Part 1: The N-Body Problem
// Original story: https://adventofcode.com/2019/day/12
// Problem: Compute total energy after 1000 steps.
// Approach: Apply pairwise gravity then position updates, sum potential*kinetic energy.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <regex>
#include <string>
#include <vector>
using I=long long;
void tick(std::vector<I>& x,std::vector<I>& v){
 for(unsigned i=0;i<x.size();++i)for(unsigned j=0;j<i;++j){I g=(x[j]>x[i])-(x[j]<x[i]);v[i]+=g;v[j]-=g;}
 for(unsigned i=0;i<x.size();++i)x[i]+=v[i];
}
I period(std::vector<I> x){auto start=x;std::vector<I> v(x.size());I n=0;do{tick(x,v);++n;}while(x!=start||std::any_of(v.begin(),v.end(),[](I t){return t!=0;}));return n;}
int main(int argc,char** argv){
 constexpr int part=1;
 std::ifstream f("input.txt");std::string s;const std::regex number("-?[0-9]+");std::array<std::vector<I>,3> axes;
 while(std::getline(f,s)){unsigned i=0;for(std::sregex_iterator it(s.begin(),s.end(),number),end;it!=end;++it)axes.at(i++).push_back(std::stoll(it->str()));}
 if(part==2){I ans=1;for(const auto& x:axes)ans=std::lcm(ans,period(x));std::cout<<ans<<'\n';}
 else{auto v=axes;for(auto& a:v)std::fill(a.begin(),a.end(),0);I steps=argc>2?std::stoll(argv[2]):1000;for(I k=0;k<steps;++k)for(unsigned i=0;i<3;++i)tick(axes[i],v[i]);I ans=0;for(unsigned i=0;i<axes[0].size();++i){I a=0,b=0;for(unsigned j=0;j<3;++j){a+=std::llabs(axes[j][i]);b+=std::llabs(v[j][i]);}ans+=a*b;}std::cout<<ans<<'\n';}
}
