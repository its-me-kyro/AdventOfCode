// 2023 Day 15 Part 2: Lens Library
// Original story: https://adventofcode.com/2023/day/15
// Problem: Compute lens focusing power.
// Approach: Maintain 256 ordered boxes; remove or update/append by label, sum indexed focal powers.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int hash(const std::string& s) {
    int v=0;
    for (unsigned char c:s) v=(v+c)*17%256;
    return v;
}
int main() {
    std::ifstream in("input.txt");
    std::string line,step;
    for(char c;in.get(c);)if(c!='\n'&&c!='\r')line.push_back(c);
    std::array<std::vector<std::pair<std::string,long long>>,256> boxes;
    long long total=0;
    std::size_t start=0;
    while(start<line.size()) {
        auto end=line.find(',',start);
        step=line.substr(start,end-start);
        if(PART==1)total+=hash(step);
        else {
            auto separator=step.find_first_of("-=");
            auto label=step.substr(0,separator);
            auto& box=boxes[hash(label)];
            auto it=std::find_if(box.begin(),box.end(),[&](const auto& p){return p.first==label;});
            if(step.at(separator)=='-'){
                if(it!=box.end())box.erase(it);
            }else{
                const auto power=std::stoll(step.substr(separator+1));
                if(it==box.end())box.emplace_back(label,power);
                else it->second=power;
            }
        }
        if(end==std::string::npos)break;
        start=end+1;
    }
    if(PART==2)
        for(std::size_t b=0;b<boxes.size();++b)
            for(std::size_t p=0;p<boxes[b].size();++p)
                total+=static_cast<long long>((b+1)*(p+1))*boxes[b][p].second;
    std::cout<<total<<'\n';
}
