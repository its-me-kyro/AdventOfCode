// 2017 Day 10 Part 1: Knot Hash
// Original story: https://adventofcode.com/2017/day/10
// Problem: Multiply first two elements after one circular reversal round.
// Approach: Reverse spans modulo 256 while updating position and skip.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
#include <iomanip>
#include <iterator>
#include <sstream>

std::vector<int> sparse_hash(const std::vector<int>& lengths,int n,int rounds) {
    std::vector<int> ring(n);
    std::iota(ring.begin(),ring.end(),0);
    int position=0, skip=0;
    for(int round=0;round<rounds;++round) for(int length:lengths) {
        if(length<0 || length>n) throw std::runtime_error("invalid knot length");
        for(int i=0;i<length/2;++i)
            std::swap(ring[(position+i)%n],ring[(position+length-1-i)%n]);
        position=(position+length+skip)%n;
        ++skip;
    }
    return ring;
}
std::vector<int> dense_hash(const std::string& payload) {
    std::vector<int> lengths;
    for(unsigned char c:payload) lengths.push_back(c);
    for(int c:{17,31,73,47,23}) lengths.push_back(c);
    const auto ring=sparse_hash(lengths,256,64);
    std::vector<int> bytes(16,0);
    for(int i=0;i<256;++i) bytes[i/16]^=ring[i];
    return bytes;
}

int main(int argc,char** argv) {
    std::ifstream f("input.txt",std::ios::binary);
    if(!f) throw std::runtime_error("input.txt not found");
    std::string s((std::istreambuf_iterator<char>(f)),{});
    while(!s.empty() && (s.back()=='\n' || s.back()=='\r')) s.pop_back();
    constexpr int part=1;
    if(part==1) {
        int n=256;
        if(argc==3 && std::string(argv[1])=="--size") n=std::stoi(argv[2]);
        else if(argc!=1) throw std::runtime_error("usage: solution [--size N]");
        if(n<2) throw std::runtime_error("list must have at least two items");
        std::vector<int> lengths;std::istringstream in(s);std::string tok;
        if(s.find_first_not_of(" \t")==std::string::npos) s.clear();
        if(!s.empty()) while(std::getline(in,tok,',')) lengths.push_back(std::stoi(tok));
        const auto ring=sparse_hash(lengths,n,1);
        std::cout << static_cast<long long>(ring[0])*ring[1] << '\n';
    } else {
        for(int b:dense_hash(s)) std::cout<<std::hex<<std::setw(2)<<std::setfill('0')<<b;
        std::cout << '\n';
    }
}
