// 2015 Day 19 Part 2: Medicine for Rudolph
// Original story: https://adventofcode.com/2015/day/19
// Problem: Find fewest substitutions from e to target.
// Approach: Search reverse rules using A* with an admissible length bound; exploit grammar structure only if verified.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <fstream>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

struct BinaryRule {int second, parent, cost;};
using Cell=std::unordered_map<int,int>;
class Grammar {
    std::unordered_map<std::string,int> ids;
public:
    std::vector<std::vector<int>> unary;
    std::vector<std::vector<BinaryRule>> binary;
    int create() {
        const int i=int(unary.size());
        unary.emplace_back();
        binary.emplace_back();
        return i;
    }
    int symbol(const std::string& name) {
        if (const auto it=ids.find(name);it!=ids.end()) return it->second;
        const int i=create();
        ids.emplace(name,i);
        return i;
    }
    std::vector<int> tokens(const std::string& s) {
        if (s.empty()) throw std::runtime_error("empty token sequence");
        std::vector<int> result;
        for (size_t i=0;i<s.size();) {
            size_t len=1;
            if (s[i]>='A' && s[i]<='Z') {
                if (i+1<s.size() && s[i+1]>='a' && s[i+1]<='z') len=2;
            } else if (s[i]!='e') throw std::runtime_error("invalid element");
            result.push_back(symbol(s.substr(i,len)));
            i+=len;
        }
        return result;
    }
    void add(const std::string& a,const std::string& b) {
        const auto lhs=tokens(a), rhs=tokens(b);
        if (lhs.size()!=1) throw std::runtime_error("one element required on left");
        int parent=lhs[0], cost=1;
        if (rhs.size()==1) {
            unary[rhs[0]].push_back(parent);
            return;
        }
        // Fresh artificial symbols represent only this rule's suffix.
        for (size_t i=0;i+2<rhs.size();++i) {
            int aux=create();
            binary[rhs[i]].push_back({aux,parent,cost});
            parent=aux;cost=0;
        }
        binary[rhs[rhs.size()-2]].push_back({rhs.back(),parent,cost});
    }
    static bool lower(Cell& cell,int symbol,int value) {
        auto [it,was_new]=cell.emplace(symbol,value);
        if (was_new) return true;
        if (value>=it->second) return false;
        it->second=value;
        return true;
    }
    void close(Cell& cell) const {
        std::queue<int> agenda;
        for (const auto& item:cell) agenda.push(item.first);
        while (!agenda.empty()) {
            const int child=agenda.front();
            agenda.pop();
            const int cost=cell.at(child)+1;
            for (int parent:unary[child])
                if (lower(cell,parent,cost)) agenda.push(parent);
        }
    }
    int solve(const std::vector<int>& word,int start) const {
        const int n=int(word.size());
        std::vector<std::vector<Cell>> chart(n,std::vector<Cell>(n+1));
        for (int i=0;i<n;++i) {
            chart[i][i+1].emplace(word[i],0); // Leave this element unchanged.
            close(chart[i][i+1]);
        }
        for (int len=2;len<=n;++len) for (int lo=0;lo+len<=n;++lo) {
            const int hi=lo+len;
            auto& cell=chart[lo][hi];
            for (int m=lo+1;m<hi;++m) {
                const auto& right=chart[m][hi];
                if (right.empty()) continue;
                for (const auto& [first,c1]:chart[lo][m])
                    for (const auto& rule:binary[first]) {
                        const auto it=right.find(rule.second);
                        if (it!=right.end()) lower(cell,rule.parent,c1+it->second+rule.cost);
                    }
            }
            close(cell);
        }
        const auto it=chart[0][n].find(start);
        if (it==chart[0][n].end()) throw std::runtime_error("target unreachable from e");
        return it->second;
    }
};
int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("missing input.txt");
    Grammar grammar;
    std::string target;
    for (std::string line;std::getline(input,line);) {
        const auto first=line.find_first_not_of(" \t\r");
        if (first==std::string::npos) continue;
        line=line.substr(first,line.find_last_not_of(" \t\r")-first+1);
        const auto arrow=line.find(" => ");
        if (arrow==std::string::npos) target=line;
        else grammar.add(line.substr(0,arrow),line.substr(arrow+4));
    }
    const auto word=grammar.tokens(target);
    const auto start=grammar.symbol("e");
    std::cout << grammar.solve(word,start) << '\n';
}
