// 2015 Day 24 Part 1: It Hangs in the Balance
// Original story: https://adventofcode.com/2015/day/24
// Problem: Find smallest first group and then least product in a three-way equal partition.
// Approach: Enumerate target-sum subsets in increasing size/product and verify remaining groups recursively.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using Mask = uint64_t;
// Decimal grade-school multiplication keeps candidate products exact.
std::string product(const std::string& a, unsigned long long x) {
    std::string b = std::to_string(x);
    std::vector<unsigned> digits(a.size()+b.size());
    for (size_t i=0;i<a.size();++i)
        for (size_t j=0;j<b.size();++j)
            digits[i+j] += unsigned(a[a.size()-1-i]-'0')*unsigned(b[b.size()-1-j]-'0');
    for (size_t i=0;i+1<digits.size();++i) {
        digits[i+1] += digits[i]/10;
        digits[i] %= 10;
    }
    while (digits.size()>1 && digits.back()==0) digits.pop_back();
    std::string answer;
    for (auto it=digits.rbegin(); it!=digits.rend(); ++it) answer.push_back(char('0'+*it));
    return answer;
}
bool smaller(const std::string& a,const std::string& b) {
    return a.size()!=b.size() ? a.size()<b.size() : a<b;
}
int index(Mask singleton) {
    int result=0;
    for (;singleton>1;singleton>>=1) ++result;
    return result;
}
class Search {
    static constexpr int groups=3;
    std::vector<long long> w, prefix{0};
    std::vector<std::unordered_map<Mask,bool>> memo;
    int n;
    Mask full;
    long long target;
    std::string best;
    bool choose(Mask whole, Mask available,long long need,Mask selected,int g) {
        if (need==0) return feasible(whole^selected,g-1);
        while (available) {
            const Mask bit=available & (0-available);
            available^=bit;
            const auto x=w[index(bit)];
            if (x<=need && choose(whole,available,need-x,selected|bit,g)) return true;
        }
        return false;
    }
    bool feasible(Mask mask,int g) {
        if (g==1) return true;
        auto& cache=memo[g];
        if (const auto it=cache.find(mask);it!=cache.end()) return it->second;
        const Mask first=mask & (0-mask);
        // Every valid partition has exactly one group containing this package.
        const auto result=choose(mask,mask^first,target-w[index(first)],first,g);
        cache[mask]=result;
        return result;
    }
    void visit(int i,int left,long long need,Mask mask,const std::string& current) {
        if (!best.empty() && !smaller(current,best)) return;
        if (!left) {
            if (need==0 && feasible(full^mask,groups-1)) best=current;
            return;
        }
        if (n-i<left || need>prefix[i+left]-prefix[i] || need<prefix[n]-prefix[n-left]) return;
        for (int j=i;j<=n-left;++j)
            if (w[j]<=need) visit(j+1,left-1,need-w[j],mask|(Mask(1)<<j),product(current,w[j]));
    }
public:
    explicit Search(std::vector<long long> weights) : w(std::move(weights)), memo(groups), n(int(w.size())) {
        if (n<1 || n>64) throw std::runtime_error("expected 1 to 64 packages");
        std::sort(w.rbegin(),w.rend());
        for (auto x:w) {
            if (x<=0 || prefix.back()>std::numeric_limits<long long>::max()-x)
                throw std::runtime_error("invalid weight or total");
            prefix.push_back(prefix.back()+x);
        }
        if (prefix.back()%groups) throw std::runtime_error("total is not divisible");
        target=prefix.back()/groups;
        full=n==64 ? ~Mask(0) : ((Mask(1)<<n)-1);
    }
    std::string solve() {
        for (int size=1;size<=n/groups;++size) {
            visit(0,size,target,0,"1");
            if (!best.empty()) return best;
        }
        throw std::runtime_error("no equal partition");
    }
};
int main() {
    std::ifstream input("input.txt");
    if (!input) throw std::runtime_error("missing input.txt");
    std::vector<long long> weights;
    for (long long w;input>>w;) weights.push_back(w);
    std::cout << Search(std::move(weights)).solve() << '\n';
}
