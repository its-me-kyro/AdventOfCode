#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
using P=array<int,4>;set<P>a;string l;int y=0;while(in>>l){for(int x=0;x<(int)l.size();x++)if(l[x]=='#')a.insert({x,y,0,0});y++;}for(int t=0;t<6;t++){map<P,int>counts;for(auto p:a)for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++)for(int w=PART==1?0:-1;w<=(PART==1?0:1);w++)if(x||y||z||w)counts[{p[0]+x,p[1]+y,p[2]+z,p[3]+w}]++;set<P>b;for(auto [p,n]:counts)if(n==3||(n==2&&a.count(p)))b.insert(p);a=move(b);}cout<<a.size()<<'\n';
}
