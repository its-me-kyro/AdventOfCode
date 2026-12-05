// 2021 Day 17 Part 1: Trick Shot
// Original story: https://adventofcode.com/2021/day/17
// Problem: Find maximum height of trajectory hitting target.
// Approach: Enumerate bounded velocities or use triangular height for negative target y.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>
using I=long long;
constexpr int PART=1;
int main(){
    std::ifstream in("input.txt");std::string s((std::istreambuf_iterator<char>(in)),{});
    std::regex r("-?[0-9]+");std::vector<I> z;
    for(std::sregex_iterator i(s.begin(),s.end(),r),e;i!=e;++i)z.push_back(std::stoll(i->str()));
    if(z.size()!=4)throw std::runtime_error("Expected four target bounds");
    for(I x:z)if(x< -1000000||x>1000000)throw std::runtime_error("Target bound outside supported integer domain");
    const I xmin=std::min(z[0],z[1]),xmax=std::max(z[0],z[1]),ymin=std::min(z[2],z[3]),ymax=std::max(z[2],z[3]);
    if(ymax>=0)throw std::runtime_error("This solver requires the official below-origin target domain");
    I hits=0,best=0;
    for(I vx0=std::min<I>(0,xmin);vx0<=std::max<I>(0,xmax);++vx0)
    for(I vy0=ymin;vy0< -ymin;++vy0){
        I x=0,y=0,vx=vx0,vy=vy0;
        for(;;){
            x+=vx;y+=vy;vx-=(vx>0)-(vx<0);--vy;
            if(x>=xmin&&x<=xmax&&y>=ymin&&y<=ymax){++hits;best=std::max(best,vy0>0?vy0*(vy0+1)/2:0);break;}
            if((y<ymin&&vy<=0)||(x<xmin&&vx<=0)||(x>xmax&&vx>=0))break;
        }
    }
    std::cout<<(PART==1?best:hits)<<'\n';
}
