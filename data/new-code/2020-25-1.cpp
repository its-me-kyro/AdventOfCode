#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long a,b;in>>a>>b;const long long mod=20201227;long long x=1,y=1;for(long long i=0;i<mod;i++){if(x==a){cout<<y<<'\n';return 0;}x=x*7%mod;y=y*b%mod;}return 1;
}
