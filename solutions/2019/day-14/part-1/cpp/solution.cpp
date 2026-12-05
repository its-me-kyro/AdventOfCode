// 2019 Day 14 Part 1: Space Stoichiometry
// Original story: https://adventofcode.com/2019/day/14
// Problem: Find ORE for one FUEL.
// Approach: Expand chemical demand using ceil batches and surplus inventory until only ORE remains.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using I=long long;using Item=std::pair<I,std::string>;using Rules=std::map<std::string,std::pair<I,std::vector<Item>>>;
Item parse(const std::string& s){std::istringstream f(s);Item i;f>>i.first>>i.second;return i;}
I ore(const Rules& rules,I amount){
 std::map<std::string,I> stock;std::vector<Item> need{{amount,"FUEL"}};I total=0;
 while(!need.empty()){auto [n,k]=need.back();need.pop_back();if(k=="ORE"){total+=n;continue;}
 I use=std::min(n,stock[k]);n-=use;stock[k]-=use;if(!n)continue;
 const auto& [size,in]=rules.at(k);I times=(n+size-1)/size;stock[k]+=times*size-n;
 for(const auto& [m,j]:in)need.emplace_back(m*times,j);
 }return total;
}
int main(int argc,char** argv){
 constexpr int part=1;std::ifstream f("input.txt");std::string s;Rules r;
 while(std::getline(f,s)){auto arrow=s.find("=>");if(arrow==std::string::npos)continue;
 auto [n,k]=parse(s.substr(arrow+2));std::istringstream lhs(s.substr(0,arrow));std::string item;std::vector<Item> in;while(std::getline(lhs,item,','))in.push_back(parse(item));r.emplace(k,std::make_pair(n,in));}
 if(part==1)std::cout<<ore(r,1)<<'\n';
 else{I budget=argc>2?std::stoll(argv[2]):1000000000000LL,lo=0,hi=1;while(ore(r,hi)<=budget){lo=hi;hi*=2;}while(hi-lo>1){I mid=lo+(hi-lo)/2;if(ore(r,mid)<=budget)lo=mid;else hi=mid;}std::cout<<lo<<'\n';}
}
