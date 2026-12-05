// 2023 Day 12 Part 1: Hot Springs
// Original story: https://adventofcode.com/2023/day/12
// Problem: Count assignments of unknown springs matching damaged group lengths.
// Approach: Memoized DP over character index, group index and current run length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

void add(std::string& a,const std::string& b) {
    std::string rev;
    std::size_t i=a.size(),j=b.size();int carry=0;
    while(i||j||carry){
        int n=carry;
        if(i)n+=a[--i]-'0';
        if(j)n+=b[--j]-'0';
        rev.push_back(static_cast<char>('0'+n%10));carry=n/10;
    }
    a.assign(rev.rbegin(),rev.rend());
}
std::string count(const std::string& row,const std::vector<int>& groups){
    std::map<std::pair<int,int>,std::string> states{{{0,0},"1"}};
    int size=static_cast<int>(groups.size());
    for(char c:row+'.'){
        std::map<std::pair<int,int>,std::string> next;
        for(const auto& [state,n]:states){
            auto [i,run]=state;
            if(c!='#'){
                if(!run)add(next[{i,0}],n);
                else if(i<size&&run==groups[i])add(next[{i+1,0}],n);
            }
            if(c!='.'&&i<size&&run<groups[i])add(next[{i,run+1}],n);
        }
        states=std::move(next);
    }
    auto it=states.find({size,0});
    return it==states.end()?"0":it->second;
}
int main(){
    constexpr int part=1;
    std::ifstream in("input.txt");std::string row,numbers,total="0";
    while(in>>row>>numbers){
        std::replace(numbers.begin(),numbers.end(),',',' ');
        std::istringstream seq(numbers);int x;
        std::vector<int> groups;
        while(seq>>x)groups.push_back(x);
        if(part==2){
            const auto first=row;
            const auto original=groups;
            for(int i=1;i<5;++i){row+='?'+first;groups.insert(groups.end(),original.begin(),original.end());}
        }
        add(total,count(row,groups));
    }
    std::cout<<total<<'\n';
}
