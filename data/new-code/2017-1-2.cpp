#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;in>>s;int n=s.size(),ans=0;for(int i=0;i<n;i++)if(s[i]==s[(i+(PART==1?1:n/2))%n])ans+=s[i]-'0';cout<<ans<<'\n';
}
