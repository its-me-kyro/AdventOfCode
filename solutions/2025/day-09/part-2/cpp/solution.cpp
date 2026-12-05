// 2025 Day 9 Part 2: Movie Theater
// Original story: https://adventofcode.com/2025/day/9
// Problem: Require rectangle filled by red/green polygon tiles.
// Approach: Coordinate-compress polygon boundaries and mark interior/exterior; test each candidate rectangle for no exterior cells with prefix sums.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
using ll=long long;
int main(){ifstream in("input.txt");string s;vector<pair<ll,ll>>p;vector<ll>xs,ys;while(getline(in,s)){if(s.empty())continue;replace(s.begin(),s.end(),',',' ');istringstream ss(s);ll x,y;ss>>x>>y;p.emplace_back(x,y);xs.push_back(x);xs.push_back(x+1);ys.push_back(y);ys.push_back(y+1);}auto norm=[](vector<ll>&v){sort(v.begin(),v.end());v.erase(unique(v.begin(),v.end()),v.end());v.insert(v.begin(),v.front()-1);v.push_back(v.back()+1);};norm(xs);norm(ys);int w=xs.size()-1,h=ys.size()-1;auto ix=[&](ll x){return int(lower_bound(xs.begin(),xs.end(),x)-xs.begin());};auto iy=[&](ll y){return int(lower_bound(ys.begin(),ys.end(),y)-ys.begin());};vector<int>pref;int stride=w+1;
if(PART==2){vector<unsigned char>g(w*h);for(int i=0;i<(int)p.size();i++){auto [a,b]=p[i];auto [c,d]=p[(i+1)%p.size()];int l=ix(min(a,c)),r=ix(max(a,c)+1),t=iy(min(b,d)),u=iy(max(b,d)+1);for(int y=t;y<u;y++)fill(g.begin()+y*w+l,g.begin()+y*w+r,1);}vector<int>q{0};g[0]=2;auto visit=[&](int i){if(!g[i]){g[i]=2;q.push_back(i);}};for(size_t k=0;k<q.size();k++){int i=q[k],x=i%w,y=i/w;if(x)visit(i-1);if(x+1<w)visit(i+1);if(y)visit(i-w);if(y+1<h)visit(i+w);}pref.resize((h+1)*stride);for(int y=0;y<h;y++){int run=0;for(int x=0;x<w;x++){run+=g[y*w+x]==2;pref[(y+1)*stride+x+1]=pref[y*stride+x+1]+run;}}}
ll best=0;for(int i=0;i<(int)p.size();i++)for(int j=i+1;j<(int)p.size();j++){auto [a,b]=p[i];auto [c,d]=p[j];ll v=(abs(a-c)+1)*(abs(b-d)+1);if(v<=best)continue;if(PART==2){int l=ix(min(a,c)),r=ix(max(a,c)+1),t=iy(min(b,d)),u=iy(max(b,d)+1);if(pref[u*stride+r]-pref[u*stride+l]-pref[t*stride+r]+pref[t*stride+l])continue;}best=v;}cout<<best<<'\n';}
