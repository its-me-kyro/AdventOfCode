#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<string>a;string s;while(in>>s)a.push_back(s);auto slope=[&](int dx,int dy){long long n=0;for(size_t y=dy;y<a.size();y+=dy)n+=a[y][(y/dy*dx)%a[y].size()]=='#';return n;};cout<<(PART==1?slope(3,1):slope(1,1)*slope(3,1)*slope(5,1)*slope(7,1)*slope(1,2))<<'\n';
}
