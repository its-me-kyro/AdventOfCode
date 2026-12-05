#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<array<long long,3>> a;array<long long,3> t;while(in>>t[0]>>t[1]>>t[2])a.push_back(t);auto ok=[](array<long long,3> b){sort(b.begin(),b.end());return b[0]+b[1]>b[2];};int count=0;if(PART==1)for(auto b:a)count+=ok(b);else for(size_t i=0;i+2<a.size();i+=3)for(int j=0;j<3;j++)count+=ok({a[i][j],a[i+1][j],a[i+2][j]});cout<<count<<'\n';
}
