// 2023 Day 18 Part 2: Lavaduct Lagoon
// Original story: https://adventofcode.com/2023/day/18
// Problem: Decode lengths/directions from hex color.
// Approach: Parse encoded instructions and apply same polygon calculation with large ints.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 2;
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// A small signed, base-10000 integer for exact coordinates and area.
struct Big {
    static constexpr int base=10000;
    int sign=0;
    std::vector<int> a;
    Big(int n=0){if(n){sign=n>0?1:-1;a.push_back(n>0?n:-n);}}
    void clean(){while(!a.empty()&&!a.back())a.pop_back();if(a.empty())sign=0;}
    Big operator-() const{Big n=*this;n.sign=-sign;return n;}
    static int mag(const Big& x,const Big& y){
        if(x.a.size()!=y.a.size())return x.a.size()<y.a.size()?-1:1;
        for(auto i=x.a.size();i-->0;)if(x.a[i]!=y.a[i])return x.a[i]<y.a[i]?-1:1;
        return 0;
    }
    friend Big operator+(const Big& x,const Big& y){
        if(!x.sign)return y;
        if(!y.sign)return x;
        Big z;
        if(x.sign==y.sign){
            z.sign=x.sign;
            int carry=0;
            for(std::size_t i=0;i<std::max(x.a.size(),y.a.size())||carry;++i){
                int v=carry+(i<x.a.size()?x.a[i]:0)+(i<y.a.size()?y.a[i]:0);
                z.a.push_back(v%base);carry=v/base;
            }
        }else{
            int order=mag(x,y);
            if(!order)return z;
            const auto& hi=order>0?x:y;
            const auto& lo=order>0?y:x;
            z.sign=hi.sign;
            int borrow=0;
            for(std::size_t i=0;i<hi.a.size();++i){
                int v=hi.a[i]-(i<lo.a.size()?lo.a[i]:0)-borrow;
                borrow=v<0;
                z.a.push_back(v+borrow*base);
            }
        }
        z.clean();return z;
    }
    friend Big operator-(const Big& x,const Big& y){return x+-y;}
    friend Big operator*(const Big& x,const Big& y){
        Big z;
        if(!x.sign||!y.sign)return z;
        z.sign=x.sign*y.sign;z.a.resize(x.a.size()+y.a.size());
        for(std::size_t i=0;i<x.a.size();++i){
            int carry=0;
            for(std::size_t j=0;j<y.a.size();++j){
                const int v=z.a[i+j]+x.a[i]*y.a[j]+carry;
                z.a[i+j]=v%base;carry=v/base;
            }
            z.a[i+y.a.size()]=carry;
        }
        z.clean();return z;
    }
    Big half() const{
        Big z=*this;int carry=0;
        for(auto i=z.a.size();i-->0;){
            const int v=z.a[i]+base*carry;z.a[i]=v/2;carry=v%2;
        }
        if(carry)throw std::runtime_error("nonintegral area");
        z.clean();return z;
    }
    static Big parse(const std::string& s,int b){
        Big n;
        for(char c:s){
            int d=c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?10+c-'a':c>='A'&&c<='F'?10+c-'A':-1;
            if(d<0||d>=b)throw std::runtime_error("invalid length");
            n=n*Big(b)+Big(d);
        }
        return n;
    }
    void print() const{
        if(!sign){std::cout<<0;return;}
        if(sign<0)std::cout<<'-';
        std::cout<<a.back();
        for(auto i=a.size()-1;i-->0;)std::cout<<std::setw(4)<<std::setfill('0')<<a[i];
    }
};
int main(){
    std::ifstream in("input.txt");
    Big x,y,cross,boundary;
    char d;
    std::string amount,color;
    while(in>>d>>amount>>color){
        if(PART==2){
            if(color.size()<5 || color.at(color.size()-2)<'0'||color.at(color.size()-2)>'3')
                throw std::runtime_error("bad color direction");
            d="RDLU"[color[color.size()-2]-'0'];
            amount=color.substr(2,color.size()-4);
        }
        const auto n=Big::parse(amount,PART==1?10:16);
        Big a=x,b=y;
        if(d=='R')a=x+n;
        else if(d=='L')a=x-n;
        else if(d=='D')b=y+n;
        else if(d=='U')b=y-n;
        else throw std::runtime_error("bad direction");
        cross=cross+x*b-y*a;
        boundary=boundary+n;x=a;y=b;
    }
    if(x.sign||y.sign)throw std::runtime_error("open trench");
    if(cross.sign<0)cross=-cross;
    ((cross+boundary).half()+Big(1)).print();
    std::cout<<'\n';
}
