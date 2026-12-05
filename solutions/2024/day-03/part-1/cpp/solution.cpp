// 2024 Day 3 Part 1: Mull It Over
// Original story: https://adventofcode.com/2024/day/3
// Problem: Sum valid mul(a,b) operations in corrupted text.
// Approach: Regex match exact syntax with 1–3 digit operands and multiply.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
string s((istreambuf_iterator<char>(in)),{});regex re(R"(mul\(([0-9]{1,3}),([0-9]{1,3})\)|do\(\)|don't\(\))");long long ans=0;bool on=true;for(sregex_iterator i(s.begin(),s.end(),re),e;i!=e;++i){if(i->str()=="do()")on=true;else if(i->str()=="don't()")on=false;else if(PART==1||on)ans+=stoi((*i)[1])*stoi((*i)[2]);}cout<<ans<<'\n';
}
