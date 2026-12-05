#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
vector<long long>a;long long x=0;string l;while(getline(in,l)){if(l.find_first_not_of(" \t\r")==string::npos){a.push_back(x);x=0;}else x+=stoll(l);}a.push_back(x);sort(a.rbegin(),a.rend());cout<<accumulate(a.begin(),a.begin()+min(a.size(),size_t(PART==1?1:3)),0LL)<<'\n';
}
