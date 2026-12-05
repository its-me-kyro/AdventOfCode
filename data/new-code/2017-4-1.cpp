constexpr int PART = 1;
#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
int main() {
    std::ifstream input("input.txt");
    std::string line, word;
    long long valid = 0;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        std::set<std::string> seen;
        bool duplicate = false;
        while (row >> word) {
            if (PART == 2) std::sort(word.begin(), word.end());
            if (!seen.insert(word).second) duplicate = true;
        }
        if (!seen.empty() && !duplicate) ++valid;
    }
    std::cout << valid << '\n';
}
