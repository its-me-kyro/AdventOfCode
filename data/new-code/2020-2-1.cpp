#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
int a,b,ans=0;char dash,c,colon;string s;while(in>>a>>dash>>b>>c>>colon>>s){int n=count(s.begin(),s.end(),c);ans+=PART==1?n>=a&&n<=b:((a>0&&a<=(int)s.size()&&s[a-1]==c)!=(b>0&&b<=(int)s.size()&&s[b-1]==c));}cout<<ans<<'\n';
}
