#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<long long>a;long long n;while(in>>n)a.push_back(n);int k=PART==1?1:3,ans=0;for(size_t i=k;i<a.size();i++)ans+=a[i]>a[i-k];cout<<ans<<'\n';
}
