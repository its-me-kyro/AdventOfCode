// 2022 Day 20 Part 1: Grove Positioning System
// Original story: https://adventofcode.com/2022/day/20
// Problem: Mix list then sum coordinates after zero.
// Approach: Track original item identities and move each by value modulo n-1.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART=1;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>
using I=long long;
I add(I a,I b){ if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))throw std::overflow_error("sum out of range"); return a+b; }
int main(){
 std::ifstream f("input.txt");std::vector<I> v;I x,key=PART==1?1:811589153LL;
 while(f>>x){if(x>std::numeric_limits<I>::max()/key||x<std::numeric_limits<I>::min()/key)throw std::overflow_error("scaled input out of range");v.push_back(x*key);}
 int n=static_cast<int>(v.size());if(n<2||std::count(v.begin(),v.end(),0)!=1)throw std::runtime_error("need at least two values and one zero");
 std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
 for(int k=0;k<(PART==1?1:10);k++)for(int i=0;i<n;i++){
  auto at=std::find(order.begin(),order.end(),i);I p=at-order.begin();order.erase(at);
  I j=(p+v[i]%(n-1))%(n-1);if(j<0)j+=n-1;order.insert(order.begin()+j,i);
 }
 int zi=std::find(v.begin(),v.end(),0)-v.begin(),z=std::find(order.begin(),order.end(),zi)-order.begin();I sum=0;
 for(int d:{1000,2000,3000})sum=add(sum,v[order[(static_cast<I>(z)+d)%n]]);
 std::cout<<sum<<'\n';
}
