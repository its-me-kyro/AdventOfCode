// 2019 Day 20 Part 2: Donut Maze
// Original story: https://adventofcode.com/2019/day/20
// Problem: Use recursive levels.
// Approach: BFS on position and level; inner increases, outer decreases, AA/ZZ only at zero.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

int main(){
    std::ifstream in("input.txt"); std::string row; std::vector<std::string> rows;
    int w=0;
    while(std::getline(in,row)){
        if(!row.empty()&&row.back()=='\r')row.pop_back();
        w=std::max(w,static_cast<int>(row.size()));rows.push_back(row);
    }
    w+=2;
    int h=static_cast<int>(rows.size())+2;
    std::string g(w*h,' ');
    for(int y=0;y<h-2;++y)g.replace((y+1)*w+1,rows[y].size(),rows[y]);
    std::vector<bool> outside(g.size());
    std::queue<int> fill;fill.push(0);outside[0]=true;
    while(!fill.empty()){
        int p=fill.front();fill.pop();
        for(int n:{p%w<w-1?p+1:-1,p%w>0?p-1:-1,p+w,p-w})
            if(n>=0&&n<w*h&&!outside[n]&&g[n]==' '){outside[n]=true;fill.push(n);}
    }
    std::map<std::string,std::vector<std::pair<int,bool>>> names;
    for(int p=0;p<w*h;++p)if(g[p]=='.')for(int d:{1,-1,w,-w}){
        int a=p+d,b=p+2*d,c=p+3*d;
        if(b<0||b>=w*h||a<0||a>=w*h)continue;
        if(g[a]>='A'&&g[a]<='Z'&&g[b]>='A'&&g[b]<='Z'){
            auto name=d>0?std::string{g[a],g[b]}:std::string{g[b],g[a]};
            names[name].emplace_back(p,c<0||c>=w*h||outside[c]);
        }
    }
    int start=names.at("AA").at(0).first,end=names.at("ZZ").at(0).first;
    names.erase("AA");names.erase("ZZ");
    std::map<int,std::pair<int,int>> portals;
    for(const auto& item:names){
        const auto& pairs=item.second;
        if(pairs.size()!=2)throw std::runtime_error("Unpaired portal");
        auto [p,a]=pairs[0];auto [q,b]=pairs[1];
        portals[p]={q,a?-1:1};portals[q]={p,b?-1:1};
    }
    // A repeated entry/exit vertex pair on nested positive levels can be removed.
    const int limit=PART==2?static_cast<int>(portals.size()*portals.size()):0;
    std::set<std::pair<int,int>> seen{{start,0}};
    std::queue<std::tuple<int,int,int>> q;q.emplace(start,0,0);
    while(!q.empty()){
        auto [p,k,d]=q.front();q.pop();
        if(p==end&&k==0){std::cout<<d<<'\n';return 0;}
        auto push=[&](int n,int m){
            if(m>=0&&m<=limit&&n>=0&&n<w*h&&g[n]=='.'&&(!m||(n!=start&&n!=end))&&seen.emplace(n,m).second)
                q.emplace(n,m,d+1);
        };
        for(int dx:{1,-1,w,-w})push(p+dx,k);
        auto t=portals.find(p);
        if(t!=portals.end())push(t->second.first,k+(PART==2?t->second.second:0));
    }
    std::cout<<-1<<'\n';
}
