// 2016 Day 17 Part 1: Two Steps Forward
// Original story: https://adventofcode.com/2016/day/17
// Problem: Find shortest route through vault doors controlled by MD5 of passcode plus path.
// Approach: BFS on position and complete path; door state depends on path, not only coordinates.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

// MD5 routine adapted from the MIT-licensed Code Express 2015 Day 4 solution,
// based on the digest construction in RFC 1321. Only used for this local puzzle.
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using U = std::uint32_t;
constexpr std::array<U,64> k = {
    0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,0xa8304613u,0xfd469501u,
    0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,
    0xf61e2562u,0xc040b340u,0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
    0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,0x676f02d9u,0x8d2a4c8au,
    0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,
    0x289b7ec6u,0xeaa127fau,0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
    0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,0xffeff47du,0x85845dd1u,
    0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u
};
constexpr int rot[4][4] = {{7,12,17,22},{5,9,14,20},{4,11,16,23},{6,10,15,21}};
U rotate(U x, int n) { return (x << n) | (x >> (32-n)); }
std::array<U,4> digest_words(const std::string& s, std::vector<unsigned char>& bytes) {
    const auto bitlen=static_cast<std::uint64_t>(s.size())*8;
    bytes.assign(((s.size()+72)/64)*64,0);
    for (std::size_t i=0;i<s.size();++i) bytes[i]=static_cast<unsigned char>(s[i]);
    bytes[s.size()]=128;
    for (int i=0;i<8;++i) bytes[bytes.size()-8+i]=static_cast<unsigned char>(bitlen>>(8*i));
    U A=0x67452301u,B=0xefcdab89u,C=0x98badcfeu,D=0x10325476u;
    for (std::size_t j=0;j<bytes.size();j+=64) {
        U m[16];
        for (int i=0;i<16;++i) {
            const auto x=j+4*i;
            m[i]=U(bytes[x]) | (U(bytes[x+1])<<8) | (U(bytes[x+2])<<16) | (U(bytes[x+3])<<24);
        }
        U a=A,b=B,c=C,d=D;
        for (int i=0;i<64;++i) {
            U f; int g;
            if (i<16) { f=(b&c)|(~b&d); g=i; }
            else if(i<32) { f=(d&b)|(~d&c); g=(5*i+1)%16; }
            else if(i<48) { f=b^c^d; g=(3*i+5)%16; }
            else { f=c^(b|~d); g=(7*i)%16; }
            U next=b+rotate(a+f+k[i]+m[g],rot[i/16][i%4]);
            a=d; d=c; c=b; b=next;
        }
        A+=a; B+=b; C+=c; D+=d;
    }
    return {A,B,C,D};
}

std::string hex_digest(const std::string& s,std::vector<unsigned char>& bytes) {
    constexpr char hex[]="0123456789abcdef";
    std::string result(32, '0');
    int j=0;
    for(U w:digest_words(s,bytes)) for(int k=0;k<4;++k) {
        unsigned b=(w>>(8*k))&255u;
        result[j++]=hex[b>>4]; result[j++]=hex[b&15];
    }
    return result;
}

#include <deque>
#include <utility>
struct State {int x,y;std::string path;};
int main() {
    std::ifstream input("input.txt"); std::string key;
    if(!(input>>key))throw std::runtime_error("Missing puzzle key");
    constexpr int dx[]{0,0,-1,1},dy[]{-1,1,0,0};
    constexpr char dirs[]="UDLR";
    std::deque<State> states;
    states.push_back({0,0,""});
    std::vector<unsigned char> bytes;
    std::size_t longest=0;
    bool found=false;
    while(!states.empty()) {
        State s=std::move(1==1?states.front():states.back());
        if(1==1)states.pop_front();else states.pop_back();
        if(s.x==3&&s.y==3) {
            if(1==1){std::cout<<s.path<<'\n';return 0;}
            found=true;if(s.path.size()>longest)longest=s.path.size();
            continue;
        }
        const U gates=digest_words(key+s.path,bytes)[0];
        constexpr int shift[]{4,0,12,8};
        for(int i=0;i<4;++i) {
            const int x=s.x+dx[i],y=s.y+dy[i];
            if(((gates>>shift[i])&15u)>=11 && x>=0&&x<4&&y>=0&&y<4)states.push_back({x,y,s.path+dirs[i]});
        }
    }
    if(found)std::cout<<longest<<'\n';else std::cout<<"no path\n";
}
