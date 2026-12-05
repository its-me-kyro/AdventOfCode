// 2018 Day 14 Part 2: Chocolate Charts
// Original story: https://adventofcode.com/2018/day/14
// Problem: Find first occurrence of input digit pattern.
// Approach: Check suffix after each appended digit or use streaming KMP.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
int main(){
    constexpr int part=2;
    std::ifstream f("input.txt");
    std::string text;
    if(!(f>>text)||text.find_first_not_of("0123456789")!=std::string::npos)
        throw std::runtime_error("expected a decimal recipe input");
    std::vector<unsigned char> score,pattern;
    for(char c:text) pattern.push_back(c-'0');
    std::vector<std::size_t> prefix(pattern.size());
    for(std::size_t i=1,j=0;i<pattern.size();++i){
        while(j&&pattern[i]!=pattern[j]) j=prefix[j-1];
        if(pattern[i]==pattern[j]) ++j;
        prefix[i]=j;
    }
    const std::size_t n=part==1?std::stoull(text):0;
    std::size_t a=0,b=1,q=0;
    auto append=[&](unsigned char d){
        score.push_back(d);
        if(part==2){
            while(q&&d!=pattern[q]) q=prefix[q-1];
            if(d==pattern[q]) ++q;
            if(q==pattern.size()){
                std::cout<<score.size()-q<<'\n';
                return true;
            }
        }
        return false;
    };
    if(append(3)||append(7)) return 0;
    while(part==2||score.size()<n||score.size()-n<10){
        int sum=score[a]+score[b];
        if(sum>=10&&append(1)) return 0;
        if(append(sum%10)) return 0;
        a=(a+1+score[a])%score.size(); b=(b+1+score[b])%score.size();
    }
    for(std::size_t i=n;i<n+10;++i) std::cout<<int(score[i]);
    std::cout<<'\n';
}
