#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
auto safe=[](const vector<int>&a){bool up=true,down=true;for(size_t i=1;i<a.size();i++){int d=a[i]-a[i-1];up&=d>=1&&d<=3;down&=d>=-3&&d<=-1;}return up||down;};string l;int ans=0;while(getline(in,l)){istringstream ss(l);vector<int>a;int x;while(ss>>x)a.push_back(x);if(a.empty())continue;bool ok=safe(a);if(PART==2&&!ok)for(size_t i=0;i<a.size();i++){auto b=a;b.erase(b.begin()+i);if(safe(b)){ok=true;break;}}ans+=ok;}cout<<ans<<'\n';
}
