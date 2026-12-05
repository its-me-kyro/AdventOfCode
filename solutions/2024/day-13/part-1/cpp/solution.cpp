// 2024 Day 13 Part 1: Claw Contraption
// Original story: https://adventofcode.com/2024/day/13
// Problem: Find minimum token costs for button equations with press limits.
// Approach: Solve 2x2 integer linear system; check nonnegative integer solutions and bounds, handle degenerate case.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <regex>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
using namespace std;
using I=int64_t;
I floor_div(I a,I b){return a/b-(a%b<0);}
tuple<I,I,I> egcd(I a,I b){
    if(!b)return {a,1,0};
    const auto [g,x,y]=egcd(b,a%b);return {g,y,x-(a/b)*y};
}
I cost(I a,I b,I c,I d,I x,I y,bool capped){
    const I det=a*d-b*c;
    if(det){
        const I n0=x*d-y*c,m0=a*y-b*x;
        if(n0%det||m0%det)return 0;
        const I n=n0/det,m=m0/det;
        return n>=0&&m>=0&&(!capped||(n<=100&&m<=100))?3*n+m:0;
    }
    if(a*y-b*x||c*y-d*x)return 0;
    const bool horizontal=a||c;
    const I u=horizontal?a:b,v=horizontal?c:d,t=horizontal?x:y;
    if(!u&&!v)return 0;
    if(!u||!v){const I step=u?u:v,k=t/step;return t%step==0&&(!capped||k<=100)?k*(u?3:1):0;}
    const auto [g,i,j]=egcd(u,v);
    if(t%g)return 0;
    const I n=i*(t/g),m=j*(t/g),dn=v/g,dm=u/g;
    I lo=-floor_div(n,dn),hi=floor_div(m,dm);
    if(capped){lo=max(lo,-floor_div(100-m,dm));hi=min(hi,floor_div(100-n,dn));}
    if(lo>hi)return 0;
    const I k=3*dn>=dm?lo:hi;
    return 3*(n+dn*k)+(m-dm*k);
}
int main(){
    constexpr int part=1;
    constexpr I offset=part==1?0:10000000000000LL;
    ifstream in("input.txt");
    if(!in)throw runtime_error("input.txt missing");
    const string s((istreambuf_iterator<char>(in)),{});
    regex integer("[-+]?\\d+");vector<I> v;
    for(sregex_iterator i(s.begin(),s.end(),integer),e;i!=e;++i)v.push_back(stoll(i->str()));
    if(v.size()%6)throw runtime_error("Each machine requires six numbers");
    I sum=0;
    for(size_t i=0;i<v.size();i+=6){
        for(size_t j=0;j<6;j++){
            if(v[i+j]<0||v[i+j]>(j<4?1000:1000000000000000LL-offset))
                throw runtime_error("Machine coordinate outside exact signed-64-bit arithmetic domain");
        }
        const I next=cost(v[i],v[i+1],v[i+2],v[i+3],v[i+4]+offset,v[i+5]+offset,part==1);
        if(next>numeric_limits<I>::max()-sum)throw overflow_error("Token total too large");
        sum+=next;
    }
    cout<<sum<<'\n';
}
