// 2020 Day 4 Part 1: Passport Processing
// Original story: https://adventofcode.com/2020/day/4
// Problem: Count passports containing required fields.
// Approach: Split blank-line records and test required key subset.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <bits/stdc++.h>
using namespace std;
constexpr int PART = 1;
int main() {
ifstream in("input.txt");
if(!in) return 1;
map<string,string>p;int ans=0;auto valid=[&](){for(auto k:{"byr","iyr","eyr","hgt","hcl","ecl","pid"})if(!p.count(k))return false;if(PART==1)return true;auto year=[&](string k,int lo,int hi){auto s=p[k];return regex_match(s,regex("[0-9]{4}"))&&stoi(s)>=lo&&stoi(s)<=hi;};smatch m;string h=p["hgt"];if(!regex_match(h,m,regex("([0-9]+)(cm|in)")))return false;int n=stoi(m[1]);return year("byr",1920,2002)&&year("iyr",2010,2020)&&year("eyr",2020,2030)&&(m[2]=="cm"?n>=150&&n<=193:n>=59&&n<=76)&&regex_match(p["hcl"],regex("#[0-9a-f]{6}"))&&regex_match(p["ecl"],regex("amb|blu|brn|gry|grn|hzl|oth"))&&regex_match(p["pid"],regex("[0-9]{9}"));};string l;while(getline(in,l)){if(l.find_first_not_of(" \t\r")==string::npos){ans+=valid();p.clear();continue;}istringstream ss(l);string t;while(ss>>t){auto i=t.find(':');p[t.substr(0,i)]=t.substr(i+1);}}ans+=valid();cout<<ans<<'\n';
}
