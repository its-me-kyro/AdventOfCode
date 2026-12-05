// 2024 Day 18 Part 2: RAM Run
// Original story: https://adventofcode.com/2024/day/18
// Problem: Find first byte disconnecting target.
// Approach: Binary search monotone reachable prefix length using BFS or reverse union-find.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
int main(int argc,char** argv) {
    int n=71;
    std::size_t count=1024;
    for(int i=1;i<argc;i+=2) {
        if(i+1>=argc)throw std::runtime_error("missing argument value");
        const std::string key=argv[i];
        if(key=="--size")n=std::stoi(argv[i+1]);
        else if(key=="--bytes"){
            const long long x=std::stoll(argv[i+1]);
            if(x<0)throw std::runtime_error("invalid byte count");
            count=static_cast<std::size_t>(x);
        } else throw std::runtime_error("unknown argument");
    }
    if(n<1||n>std::numeric_limits<int>::max()/n)throw std::runtime_error("invalid grid size");
    std::ifstream input("input.txt");
    std::vector<std::pair<int,int>> points;
    std::string line;
    while(std::getline(input,line)) {
        if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
        const auto comma=line.find(',');
        if(comma==std::string::npos)throw std::runtime_error("invalid byte");
        const int x=std::stoi(line.substr(0,comma)), y=std::stoi(line.substr(comma+1));
        if(x<0||x>=n||y<0||y>=n)throw std::runtime_error("byte outside grid");
        points.emplace_back(x,y);
    }
    const auto shortest=[&](std::size_t k) {
        const int goal=n*n-1;
        std::vector<bool> seen(n*n,false);
        for(std::size_t i=0;i<std::min(k,points.size());++i)seen[points[i].second*n+points[i].first]=true;
        if(seen[0]||seen[goal])return -1;
        std::vector<int> q{0};
        seen[0]=true;
        const auto add=[&](int v){if(!seen[v]){seen[v]=true;q.push_back(v);}};
        std::size_t head=0;
        int distance=0;
        while(head<q.size()) {
            const auto stop=q.size();
            while(head<stop) {
                const int p=q[head++];
                if(p==goal)return distance;
                const int x=p%n,y=p/n;
                if(x>0)add(p-1);
                if(x+1<n)add(p+1);
                if(y>0)add(p-n);
                if(y+1<n)add(p+n);
            }
            ++distance;
        }
        return -1;
    };
    if(PART==1){std::cout<<shortest(count)<<'\n';return 0;}
    if(shortest(points.size())!=-1){std::cout<<"none\n";return 0;}
    std::size_t lo=0,hi=points.size();
    while(hi-lo>1){const auto mid=lo+(hi-lo)/2;if(shortest(mid)==-1)hi=mid;else lo=mid;}
    const auto [x,y]=points[hi-1];
    std::cout<<x<<','<<y<<'\n';
}
