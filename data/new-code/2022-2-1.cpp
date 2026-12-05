#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
char x,y;int ans=0;while(in>>x>>y){int a=x-'A',b=y-'X';if(PART==2){ans+=3*b;ans+=(a+b+2)%3+1;}else ans+=b+1+((b-a+3)%3==0?3:(b-a+3)%3==1?6:0);}cout<<ans<<'\n';
}
