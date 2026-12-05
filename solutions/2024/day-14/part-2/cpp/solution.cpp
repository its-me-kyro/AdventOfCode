// 2024 Day 14 Part 2: Restroom Redoubt
// Original story: https://adventofcode.com/2024/day/14
// Problem: Find time of displayed tree pattern.
// Approach: Search one lcm(width,height) period, score compactness/adjacency and inspect candidate rendering.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using I=int64_t;
int mod(I n,int d){return static_cast<int>((n%d+d)%d);}
int main(int argc,char**argv){
    constexpr int part=2;
    int w=101,h=103;I secs=100,at=-1;bool show=false;
    for(int i=1;i<argc;i++){
        const string k=argv[i];
        if(k=="--raster"){show=true;continue;}
        if(i+1==argc)throw runtime_error("Option needs a number");
        const string txt=argv[++i];
        if(txt.empty()||txt.find_first_not_of("0123456789")!=string::npos)throw runtime_error("Expected nonnegative number");
        const I v=stoll(txt);
        if(k=="--width"||k=="--height"){
            if(v<1||v>999||v%2==0)throw runtime_error("Use odd dimensions 1..999");
            (k=="--width"?w:h)=static_cast<int>(v);
        }else if(k=="--seconds")secs=v;
        else if(k=="--at")at=v;
        else throw runtime_error("Unknown option");
    }
    ifstream in("input.txt");string line;
    if(!in)throw runtime_error("input.txt missing");
    const regex pattern(R"(\s*p=(-?\d+),(-?\d+)\s+v=(-?\d+),(-?\d+)\s*)");
    vector<array<int,4>> robots;
    while(getline(in,line)){
        if(line.find_first_not_of(" \t\r")==string::npos)continue;
        smatch m;
        if(!regex_match(line,m,pattern))throw runtime_error("Invalid robot");
        robots.push_back({mod(stoll(m[1]),w),mod(stoll(m[2]),h),mod(stoll(m[3]),w),mod(stoll(m[4]),h)});
    }
    if(robots.empty()||robots.size()>1000000)throw runtime_error("Unsupported robot count");
    const auto point=[&](const array<int,4>& r,I t){
        return pair<int,int>{mod(r[0]+(t%w)*r[2],w),mod(r[1]+(t%h)*r[3],h)};
    };
    const auto print_raster=[&](I t){
        vector<string> map(h,string(w,'.'));
        for(const auto& r:robots){const auto [x,y]=point(r,t);map[y][x]='#';}
        for(const auto& row:map)cout<<row<<'\n';
    };
    if(part==1){
        array<I,4> q{};
        for(const auto& r:robots){const auto [x,y]=point(r,secs);if(x!=w/2&&y!=h/2)++q[(x>w/2)+2*(y>h/2)];}
        I result=1;
        for(const auto n:q){if(n==0){result=0;break;}}
        if(result)for(const auto n:q){if(result>numeric_limits<I>::max()/n)throw overflow_error("Safety product overflow");result*=n;}
        cout<<result<<'\n';return 0;
    }
    if(at>=0){if(!show)throw runtime_error("--at is a raster diagnostic and requires --raster");print_raster(at);return 0;}
    int px=1,py=1;
    for(const auto& r:robots){px=lcm(px,w/gcd(w,r[2]));py=lcm(py,h/gcd(h,r[3]));}
    const auto axis=[&](int period,int lim,size_t k){
        vector<I> scores(period);
        for(int t=0;t<period;t++){
            vector<int> hist(lim);
            for(const auto& r:robots)++hist[(r[k]+r[k+2]*t)%lim];
            I count=0,weighted=0;
            for(int x=0;x<lim;x++){const I n=hist[x];scores[t]+=n*(x*count-weighted);count+=n;weighted+=n*x;}
        }
        return scores;
    };
    const auto horiz=axis(px,w,0),vert=axis(py,h,1);
    I best=numeric_limits<I>::max();int answer=0,tied=0;
    for(int t=0;t<lcm(px,py);t++){
        const I score=horiz[t%px]+vert[t%py];
        if(score<best){best=score;answer=t;tied=1;}
        else if(score==best)++tied;
    }
    if(tied!=1)throw runtime_error("More than one compact frame; inspect with --at TIME --raster");
    if(show)print_raster(answer);else cout<<answer<<'\n';
}
