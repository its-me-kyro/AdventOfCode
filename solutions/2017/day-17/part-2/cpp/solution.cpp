// 2017 Day 17 Part 2: Spinlock
// Original story: https://adventofcode.com/2017/day/17
// Problem: Find value after zero after 50 million insertions.
// Approach: Track insertion position and only update result when position is one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
int main(int argc,char** argv){
 std::ifstream in("input.txt");int s;in>>s;
 int n=PART==1?2017:50000000;
 for(int i=1;i+1<argc;++i)if(std::string(argv[i])=="--insertions")n=std::stoi(argv[++i]);
 int pos=0,after_zero=0;
 if(PART==1){
   std::vector<int> ring{0};
   for(int i=1;i<=n;++i){pos=static_cast<int>((pos+static_cast<long long>(s))%i)+1;ring.insert(ring.begin()+pos,i);}
   std::cout<<ring[(pos+1)%ring.size()]<<'\n';
 } else {
   for(int i=1;i<=n;++i){pos=static_cast<int>((pos+static_cast<long long>(s))%i)+1;if(pos==1)after_zero=i;}
   std::cout<<after_zero<<'\n';
 }
}
