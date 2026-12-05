// 2017 Day 15 Part 2: Dueling Generators
// Original story: https://adventofcode.com/2017/day/15
// Problem: Use filtered generators and 5 million pairs.
// Approach: Skip A values not divisible by 4 and B not divisible by 8 before comparing.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
int main(int argc,char** argv){
 std::ifstream in("input.txt"); std::string line,word; std::int64_t a=0,b=0;
 std::getline(in,line);std::istringstream x(line);while(x>>word){} a=std::stoll(word);
 std::getline(in,line);std::istringstream y(line);while(y>>word){} b=std::stoll(word);
 int n=PART==1?40000000:5000000;
 for(int i=1;i+1<argc;++i)if(std::string(argv[i])=="--pairs") n=std::stoi(argv[++i]);
 int matches=0;
 for(int i=0;i<n;++i){
   do {a=a*16807%2147483647;}while(PART==2&&(a&3));
   do {b=b*48271%2147483647;}while(PART==2&&(b&7));
   matches+=(a&65535)==(b&65535);
 }
 std::cout<<matches<<'\n';
}
