// 2017 Day 14 Part 1: Disk Defragmentation
// Original story: https://adventofcode.com/2017/day/14
// Problem: Count used squares in 128 knot-hash rows.
// Approach: Hash key-row, convert to 128 bits and sum popcounts.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
#include <iterator>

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

int main(){
    std::ifstream f("input.txt",std::ios::binary);if(!f) return 1;
    std::string key((std::istreambuf_iterator<char>(f)),{});
    while(!key.empty() && (key.back()=='\n'||key.back()=='\r'))key.pop_back();
    constexpr int n=128;
    std::vector<int> grid(n*n);
    int used=0;
    for(int y=0;y<n;++y){
        const auto row=dense_hash(key+"-"+std::to_string(y));
        for(int x=0;x<n;++x){
            const int bit=(row[x/8]>>(7-x%8))&1;
            grid[y*n+x]=bit;used+=bit;
        }
    }
    if(1==1){std::cout<<used<<'\n';return 0;}
    int regions=0;
    for(int p=0;p<n*n;++p)if(grid[p]){
        ++regions;
        grid[p]=0;
        std::vector<int> todo{p};
        const auto push=[&](int q){if(grid[q]){grid[q]=0;todo.push_back(q);}};
        while(!todo.empty()){
            const int q=todo.back(),x=q%n,y=q/n;
            todo.pop_back();
            if(x>0)push(q-1);
            if(x+1<n)push(q+1);
            if(y>0)push(q-n);
            if(y+1<n)push(q+n);
        }
    }
    std::cout<<regions<<'\n';
}
