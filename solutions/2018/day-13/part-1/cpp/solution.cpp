// 2018 Day 13 Part 1: Mine Cart Madness
// Original story: https://adventofcode.com/2018/day/13
// Problem: Find first cart collision.
// Approach: Simulate reading-order turns, track occupied positions and curve/intersection direction.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
struct Cart {int x,y,d,t=0;bool alive=true;};
int main(){
    constexpr int part=1;
    const int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
    std::ifstream f("input.txt");
    std::vector<std::string> track;
    std::vector<Cart> carts;
    std::string row;
    while(std::getline(f,row)){
        if(!row.empty()&&row.back()=='\r') row.pop_back();
        for(std::size_t x=0;x<row.size();++x){
            auto d=std::string("^>v<").find(row[x]);
            if(d!=std::string::npos){
                carts.push_back({int(x),int(track.size()),int(d)});
                row[x]=d%2?'-':'|';
            }
        }
        track.push_back(row);
    }
    std::set<std::vector<std::tuple<int,int,int,int>>> seen;
    while(true){
        std::vector<Cart*> active;
        for(auto& c:carts) if(c.alive) active.push_back(&c);
        std::sort(active.begin(),active.end(),[](Cart* a,Cart* b){
            return std::tie(a->y,a->x)<std::tie(b->y,b->x);
        });
        if(active.empty()||(part==2&&active.size()==1)){
            if(active.empty()) std::cout<<"none\n";
            else std::cout<<active[0]->x<<','<<active[0]->y<<'\n';
            return 0;
        }
        using Pos=std::pair<int,int>;
        std::map<Pos,Cart*> at;
        std::vector<std::tuple<int,int,int,int>> state;
        for(auto* c:active){
            at[{c->x,c->y}]=c;
            state.emplace_back(c->x,c->y,c->d,c->t);
        }
        if(!seen.insert(state).second){std::cout<<"none\n";return 0;}
        for(auto* c:active){
            if(!c->alive) continue;
            at.erase({c->x,c->y});c->x+=dx[c->d];c->y+=dy[c->d];
            auto hit=at.find({c->x,c->y});
            if(hit!=at.end()){
                if(part==1){std::cout<<c->x<<','<<c->y<<'\n';return 0;}
                hit->second->alive=false;c->alive=false;at.erase(hit);continue;
            }
            if(c->y<0||c->y>=int(track.size())||c->x<0||c->x>=int(track[c->y].size()))
                throw std::runtime_error("cart left track");
            char tile=track[c->y][c->x];
            if(tile=='/') c->d^=1;
            else if(tile=='\\') c->d^=3;
            else if(tile=='+'){c->d=(c->d+c->t+3)%4;c->t=(c->t+1)%3;}
            else if(tile!='|'&&tile!='-') throw std::runtime_error("cart left track");
            at[{c->x,c->y}]=c;
        }
    }
}
