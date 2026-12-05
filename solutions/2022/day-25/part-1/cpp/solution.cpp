// 2022 Day 25 Part 1: Full of Hot Air
// Original story: https://adventofcode.com/2022/day/25
// Problem: Sum balanced base-five SNAFU numbers.
// Approach: Decode digits 2,1,0,-1,-2; encode sum by repeated division with carry for remainders 3/4.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
int main(){
 std::ifstream f("input.txt");std::string line,out;const std::string digits="=-012";std::vector<long long> cols;
 while(f>>line){
  if(cols.size()<line.size())cols.resize(line.size());
  for(std::size_t i=0;i<line.size();i++){auto d=digits.find(line[line.size()-i-1]);if(d==std::string::npos)throw std::runtime_error("invalid digit");cols[i]+=static_cast<long long>(d)-2;}
 }
 long long carry=0;auto collect=[&](long long v){long long r=((v%5+2)%5+5)%5-2;out.push_back(digits[r+2]);carry=(v-r)/5;};
 for(auto x:cols)collect(x+carry);
 while(carry)collect(carry);
 while(!out.empty()&&out.back()=='0')out.pop_back();
 if(out.empty())out="0";
 std::reverse(out.begin(),out.end());std::cout<<out<<'\n';
}
