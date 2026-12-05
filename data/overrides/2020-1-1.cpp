#include <fstream>
#include <iostream>
#include <unordered_set>
int main() {
    std::ifstream in("input.txt");
    std::unordered_set<long long> seen;
    long long n;
    while (in >> n) {
        if (seen.count(2020-n)) { std::cout << n*(2020-n) << "\n"; return 0; }
        seen.insert(n);
    }
}
