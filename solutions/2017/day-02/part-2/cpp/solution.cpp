// 2017 Day 2 Part 2: Corruption Checksum
// Original story: https://adventofcode.com/2017/day/2
// Problem: Sum each row's evenly divisible pair quotient.
// Approach: Test distinct pairs in descending magnitude and add the exact quotient.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string l;long long ans=0;while(getline(in,l)){istringstream ss(l);vector<long long> a;long long x;while(ss>>x)a.push_back(x);if(a.empty())continue;if(PART==1){ans+=*max_element(a.begin(),a.end())-*min_element(a.begin(),a.end());continue;}bool done=false;for(size_t i=0;i<a.size()&&!done;i++)for(size_t j=0;j<a.size();j++)if(i!=j&&a[j]&&a[i]%a[j]==0){ans+=a[i]/a[j];done=true;break;}}cout<<ans<<'\n';
}
