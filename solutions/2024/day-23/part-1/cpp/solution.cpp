// 2024 Day 23 Part 1: LAN Party
// Original story: https://adventofcode.com/2024/day/23
// Problem: Count triangles containing a t-prefixed computer.
// Approach: Intersect neighbor sets for ordered edges, count each triangle once.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
using Set=std::set<int>;
Set intersect(const Set& a,const Set& b){
    Set result;
    std::set_intersection(a.begin(),a.end(),b.begin(),b.end(),std::inserter(result,result.end()));
    return result;
}
int main(){
    constexpr int part=1;
    std::ifstream in("input.txt");std::string row;
    std::map<std::string,std::set<std::string>> graph;
    while(in>>row){
        auto i=row.find('-');
        if(i==std::string::npos||i==0||i+1==row.size()||row.find('-',i+1)!=std::string::npos)
            throw std::invalid_argument("invalid edge");
        auto a=row.substr(0,i),b=row.substr(i+1);
        graph[a];graph[b];
        if(a!=b){graph[a].insert(b);graph[b].insert(a);}
    }
    std::vector<std::string> name;
    std::map<std::string,int> id;
    for(const auto& item:graph){id[item.first]=static_cast<int>(name.size());name.push_back(item.first);}
    int n=static_cast<int>(name.size());
    std::vector<Set> adj(n);
    for(const auto& [a,neigh]:graph)for(const auto& b:neigh)adj[id[a]].insert(id[b]);
    if(part==1){
        long long count=0;
        for(int a=0;a<n;++a)for(int b:adj[a])if(b>a)
            for(int c:intersect(adj[a],adj[b]))if(c>b&&(name[a][0]=='t'||name[b][0]=='t'||name[c][0]=='t'))++count;
        std::cout<<count<<'\n';return 0;
    }
    std::vector<int> best,clique;
    std::function<void(Set,Set)> search=[&](Set p,Set x){
        if(clique.size()+p.size()<best.size())return;
        if(p.empty()&&x.empty()){
            auto s=clique;std::sort(s.begin(),s.end());
            if(s.size()>best.size()||(s.size()==best.size()&&s<best))best=s;
            return;
        }
        int pivot=-1;std::size_t max_neighbors=0;
        auto consider=[&](int v){
            auto s=intersect(p,adj[v]).size();
            if(pivot<0||s>max_neighbors){pivot=v;max_neighbors=s;}
        };
        for(int v:p)consider(v);
        for(int v:x)consider(v);
        std::vector<int> branches;
        for(int v:p)if(pivot<0||!adj[pivot].count(v))branches.push_back(v);
        for(int v:branches){
            clique.push_back(v);search(intersect(p,adj[v]),intersect(x,adj[v]));clique.pop_back();
            p.erase(v);x.insert(v);
        }
    };
    Set initial;
    for(int i=0;i<n;++i)initial.insert(i);
    search(initial,{});
    for(std::size_t i=0;i<best.size();++i){if(i)std::cout<<',';std::cout<<name[best[i]];}
    std::cout<<'\n';
}
