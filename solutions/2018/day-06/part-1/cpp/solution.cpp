// 2018 Day 6 Part 1: Chronal Coordinates
// Original story: https://adventofcode.com/2018/day/6
// Problem: Find largest finite Manhattan Voronoi area.
// Approach: Assign unique nearest point in bounding rectangle; discard owners touching boundary.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
constexpr int PART = 1;
int main(int argc, char** argv) {
    ifstream in("input.txt");
    vector<long long> xs, ys;
    long long x, y;
    char comma;
    while (in >> x >> comma >> y) {
        if (comma != ',') throw runtime_error("Expected comma");
        xs.push_back(x); ys.push_back(y);
    }
    if (xs.empty()) throw runtime_error("No seed points");
    const auto [lx,hx] = minmax_element(xs.begin(), xs.end());
    const auto [ly,hy] = minmax_element(ys.begin(), ys.end());
    const long long x0=*lx, x1=*hx, y0=*ly, y1=*hy;
    if (PART == 1) {
        vector<long long> areas(xs.size());
        vector<bool> infinite(xs.size());
        for (y=y0; y<=y1; ++y) for (x=x0; x<=x1; ++x) {
            long long best = numeric_limits<long long>::max();
            int owner = -1;
            for (size_t i=0; i<xs.size(); ++i) {
                long long d = llabs(x-xs[i])+llabs(y-ys[i]);
                if (d<best) { best=d; owner=static_cast<int>(i); }
                else if (d==best) owner=-1;
            }
            if (owner<0) continue;
            ++areas[owner];
            if (x==x0 || x==x1 || y==y0 || y==y1) infinite[owner]=true;
        }
        long long answer=0;
        for (size_t i=0; i<areas.size(); ++i) if (!infinite[i]) answer=max(answer,areas[i]);
        cout << answer << '\n';
    } else {
        long long threshold=10000;
        if (argc!=1) {
            if (argc!=3 || string(argv[1])!="--threshold") throw runtime_error("usage: --threshold value");
            threshold=stoll(argv[2]);
        }
        if (threshold<1) { cout << 0 << '\n'; return 0; }
        const long long margin = threshold / static_cast<long long>(xs.size()) + 1;
        vector<long long> vertical;
        for (y=y0-margin; y<=y1+margin; ++y) {
            long long sum=0;
            for (auto v:ys) sum+=llabs(y-v);
            vertical.push_back(sum);
        }
        sort(vertical.begin(),vertical.end());
        long long answer=0;
        for (x=x0-margin; x<=x1+margin; ++x) {
            long long sum=0;
            for (auto v:xs) sum+=llabs(x-v);
            answer+=lower_bound(vertical.begin(),vertical.end(),threshold-sum)-vertical.begin();
        }
        cout << answer << '\n';
    }
}
