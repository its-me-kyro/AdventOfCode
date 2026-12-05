// 2016 Day 1 Part 1: No Time for a Taxicab
// Original story: https://adventofcode.com/2016/day/1
// Problem: Compute final Manhattan distance after turns and moves.
// Approach: Update heading modulo four, then add vector times distance.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s;getline(in,s);istringstream ss(s);string t;int x=0,y=0,d=0,dx[]={0,1,0,-1},dy[]={1,0,-1,0};set<pair<int,int>>seen{{0,0}};while(getline(ss,t,',')){t.erase(remove_if(t.begin(),t.end(),[](char c){return isspace(c);}),t.end());if(t.empty())continue;d=(d+(t[0]=='R'?1:3))%4;for(int n=stoi(t.substr(1));n--;){x+=dx[d];y+=dy[d];if(PART==2&&!seen.insert({x,y}).second){cout<<abs(x)+abs(y)<<'\n';return 0;}}}if(PART==1)cout<<abs(x)+abs(y)<<'\n';else return 1;
}
