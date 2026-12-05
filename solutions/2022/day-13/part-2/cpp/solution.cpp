// 2022 Day 13 Part 2: Distress Signal
// Original story: https://adventofcode.com/2022/day/13
// Problem: Find product of divider packet indices after sorting.
// Approach: Sort all packets with same comparator and locate inserted dividers by identity.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
constexpr int part=2;
struct Node { bool num=false; std::string val; std::vector<Node> kids; };
struct Parser{
    const std::string& s;std::size_t p=0;
    void ws(){while(p<s.size()&&std::isspace(static_cast<unsigned char>(s[p])))++p;}
    Node node(){
        ws();if(p==s.size())throw std::runtime_error("missing value");
        if(s[p]=='['){
            Node n;++p;ws();if(p<s.size()&&s[p]==']'){++p;return n;}
            while(true){
                n.kids.push_back(node());ws();if(p==s.size())throw std::runtime_error("missing bracket");
                char sep=s[p++];if(sep==']')return n;if(sep!=',')throw std::runtime_error("missing comma");
            }
        }
        bool neg=s[p]=='-';if(neg)++p;std::size_t start=p;
        while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p])))++p;
        if(start==p)throw std::runtime_error("invalid integer");
        while(start+1<p&&s[start]=='0')++start;
        std::string v=s.substr(start,p-start);if(neg&&v!="0")v='-'+v;
        return Node{true,v,{}};
    }
};
int cmp(const Node&a,const Node&b){
    if(a.num&&b.num){
        bool an=a.val[0]=='-',bn=b.val[0]=='-';if(an!=bn)return an?-1:1;
        int sign=an?-1:1;
        if(a.val.size()!=b.val.size())return a.val.size()<b.val.size()?-sign:sign;
        return a.val<b.val?-sign:a.val>b.val?sign:0;
    }
    std::size_t n=a.num?1:a.kids.size(),m=b.num?1:b.kids.size();
    for(std::size_t i=0;i<std::min(n,m);++i){
        int c=cmp(a.num?a:a.kids[i],b.num?b:b.kids[i]);if(c)return c;
    }
    return n<m?-1:n>m?1:0;
}
Node parse(const std::string&s){Parser p{s};auto n=p.node();p.ws();if(p.p!=s.size())throw std::runtime_error("trailing packet data");return n;}
struct Packet{Node n;int divider;};
int main(){
    std::ifstream in("input.txt");if(!in)throw std::runtime_error("missing input");
    std::vector<Packet> packets;std::string line;
    while(std::getline(in,line))if(line.find_first_not_of(" \t\r")!=std::string::npos)packets.push_back({parse(line),0});
    long long answer=0;
    if(part==1){
        if(packets.size()%2)throw std::runtime_error("missing paired packet");
        for(std::size_t i=0;i<packets.size();i+=2)if(cmp(packets[i].n,packets[i+1].n)<0)answer+=static_cast<long long>(i/2+1);
    }else{
        packets.push_back({parse("[[2]]"),1});packets.push_back({parse("[[6]]"),2});
        std::stable_sort(packets.begin(),packets.end(),[](const Packet&a,const Packet&b){return cmp(a.n,b.n)<0;});
        answer=1;for(std::size_t i=0;i<packets.size();++i)if(packets[i].divider)answer*=static_cast<long long>(i+1);
    }
    std::cout<<answer<<'\n';
}
