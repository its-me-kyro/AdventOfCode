// 2024 Day 11 Part 1: Plutonian Pebbles
// Original story: https://adventofcode.com/2024/day/11
// Problem: Count stones after 25 blinks.
// Approach: Apply 0→1, split even digit lengths, otherwise multiply by 2024 using frequency map.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
string normalize(const string& s){
    const auto p=s.find_first_not_of('0');
    return p==string::npos?"0":s.substr(p);
}
string add(string a,string b){
    size_t i=a.size(),j=b.size(); string rev; int c=0;
    while(i||j||c){int t=c;if(i)t+=a[--i]-'0';if(j)t+=b[--j]-'0';rev+=static_cast<char>('0'+t%10);c=t/10;}
    reverse(rev.begin(),rev.end());return rev;
}
string multiply2024(const string& s){
    string rev; int carry=0;
    for(auto it=s.rbegin();it!=s.rend();++it){
        const int t=(*it-'0')*2024+carry;rev+=static_cast<char>('0'+t%10);carry=t/10;
    }
    while(carry){rev+=static_cast<char>('0'+carry%10);carry/=10;}
    reverse(rev.begin(),rev.end());return normalize(rev);
}
int main(int argc,char** argv){
    constexpr int part=1;
    int steps=part==1?25:75;
    if(argc>1){
        if(argc!=3||string(argv[1])!="--blinks"||string(argv[2]).empty()||string(argv[2]).find_first_not_of("0123456789")!=string::npos)throw runtime_error("Use --blinks 0..200");
        steps=stoi(argv[2]);
    }
    if(steps<0||steps>200)throw runtime_error("Use --blinks 0..200");
    vector<unordered_map<string,string>> memo(steps+1);
    function<string(const string&,int)> count=[&](const string& s,int n)->string{
        if(n==0)return "1";
        auto& cache=memo[n];
        if(auto i=cache.find(s);i!=cache.end())return i->second;
        string r;
        if(s=="0")r=count("1",n-1);
        else if(s.size()%2==0){
            auto k=s.size()/2;
            r=add(count(normalize(s.substr(0,k)),n-1),count(normalize(s.substr(k)),n-1));
        }else r=count(multiply2024(s),n-1);
        cache.emplace(s,r);return r;
    };
    ifstream in("input.txt");
    if(!in)throw runtime_error("input.txt missing");
    string s,total="0";
    while(in>>s){
        if(s.find_first_not_of("0123456789")!=string::npos)throw runtime_error("Invalid engraving");
        total=add(total,count(normalize(s),steps));
    }
    cout<<total<<'\n';
}
