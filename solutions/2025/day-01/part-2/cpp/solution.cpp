// 2025 Day 1 Part 2: Secret Entrance
// Original story: https://adventofcode.com/2025/day/1
// Problem: Count every zero crossing including intermediate clicks.
// Approach: For right moves count multiples of 100 in (position,position+distance]; for left count multiples in [position-distance,position), then update modulo.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 2;
int main() {
ifstream in("input.txt");
if(!in) return 1;
long long pos=50,ans=0;char c;long long n;auto floor100=[](long long x){return x>=0?x/100:(x-99)/100;};while(in>>c>>n){long long d=c=='R'?n:-n;if(PART==2)ans+=d>=0?floor100(pos+d)-floor100(pos):floor100(pos-1)-floor100(pos+d-1);pos=((pos+d)%100+100)%100;if(PART==1)ans+=pos==0;}cout<<ans<<'\n';
}
