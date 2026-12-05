// 2020 Day 9 Part 1: Encoding Error
// Original story: https://adventofcode.com/2020/day/9
// Problem: Find first value not sum of two distinct previous 25 entries.
// Approach: Maintain window and test two-sum with multiplicities.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main(int argc, char** argv) {
ifstream in("input.txt");
if(!in) return 1;
vector<long long>a;long long n;while(in>>n)a.push_back(n);int k=25;for(int i=1;i+1<argc;i++)if(string(argv[i])=="--preamble")k=stoi(argv[i+1]);long long target=0;bool found=false;for(int i=k;i<(int)a.size();i++){set<long long>s;bool ok=false;for(int j=i-k;j<i;j++){if(s.count(a[i]-a[j])){ok=true;break;}s.insert(a[j]);}if(!ok){target=a[i];found=true;break;}}if(!found)return 1;if(PART==1){cout<<target<<'\n';return 0;}map<long long,int>s{{0,0}};long long sum=0;for(int i=1;i<=(int)a.size();i++){sum+=a[i-1];if(s.count(sum-target)&&i-s[sum-target]>=2){int j=s[sum-target];cout<<*min_element(a.begin()+j,a.begin()+i)+*max_element(a.begin()+j,a.begin()+i)<<'\n';return 0;}s.emplace(sum,i);}return 1;
}
