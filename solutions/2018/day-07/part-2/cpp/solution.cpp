// 2018 Day 7 Part 2: The Sum of Its Parts
// Original story: https://adventofcode.com/2018/day/7
// Problem: Find completion time with multiple workers and letter-based durations.
// Approach: Simulate completion events, releasing dependencies and assigning ready tasks.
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
constexpr int PART = 2;
int main(int argc, char** argv) {
    int workers=5, base=60;
    for (int i=1; i<argc; i+=2) {
        if (i+1>=argc) throw runtime_error("Option value missing");
        if (string(argv[i])=="--workers") workers=stoi(argv[i+1]);
        else if (string(argv[i])=="--base") base=stoi(argv[i+1]);
        else throw runtime_error("Unknown option");
    }
    if (workers<1 || base<0) throw runtime_error("Invalid scheduling parameters");
    ifstream in("input.txt");
    const regex rule(R"(Step ([A-Z]) must be finished before step ([A-Z]) can begin\.)");
    map<char,set<char>> needs;
    for (string line; getline(in,line);) {
        smatch m;
        if (regex_search(line,m,rule)) {
            char predecessor=m[1].str()[0], successor=m[2].str()[0];
            needs[predecessor];
            needs[successor].insert(predecessor);
        }
    }
    set<char> done;
    map<char,long long> active;
    string order;
    long long now=0;
    while (done.size()<needs.size()) {
        vector<char> ready;
        for (const auto& [task,deps] : needs)
            if (!done.count(task) && !active.count(task) && includes(done.begin(),done.end(),deps.begin(),deps.end()))
                ready.push_back(task);
        if (PART==1) {
            if (ready.empty()) throw runtime_error("Dependency cycle");
            order+=ready.front();
            done.insert(ready.front());
            continue;
        }
        for (char task:ready) {
            if (active.size()==static_cast<size_t>(workers)) break;
            active[task]=now+base+(task-'A'+1);
        }
        if (active.empty()) throw runtime_error("Dependency cycle");
        now=numeric_limits<long long>::max();
        for (const auto& [task,finished]:active) now=min(now,finished);
        for (auto it=active.begin(); it!=active.end();) {
            if (it->second==now) { done.insert(it->first);it=active.erase(it); }
            else ++it;
        }
    }
    if (PART==1) cout << order << '\n';
    else cout << now << '\n';
}
