// 2026 Day 7 Part 2: Lava Flows
// Original story: https://adventofcode.com/2026/day/7
// Problem: Find the coordinates of the location literally named X, even when multiple clues name the same location.
// Approach: Order X last and eliminate other variables using exact integer row operations. Read X from its pivot row.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.9

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;
const string target_name = "X";

// Small signed arbitrary-precision integer, so this needs only standard C++17.
class Int {
    static constexpr int B = 10000;
    vector<int> digits;
    int sign = 0;

    void trim() {
        while (!digits.empty() && digits.back() == 0) digits.pop_back();
        if (digits.empty()) sign = 0;
    }
    static int compare_abs(const Int& a, const Int& b) {
        if (a.digits.size() != b.digits.size()) return a.digits.size() < b.digits.size() ? -1 : 1;
        for (size_t i = a.digits.size(); i-- > 0;)
            if (a.digits[i] != b.digits[i]) return a.digits[i] < b.digits[i] ? -1 : 1;
        return 0;
    }
    static Int subtract_abs(Int a, const Int& b) {
        // Precondition: |a| >= |b|.
        int borrow = 0;
        for (size_t i = 0; i < a.digits.size(); ++i) {
            int value = a.digits[i] - (i < b.digits.size() ? b.digits[i] : 0) - borrow;
            borrow = value < 0;
            a.digits[i] = value + borrow * B;
        }
        a.trim();
        return a;
    }
    Int times_digit(int d) const {
        if (!sign || !d) return {};
        Int out;
        out.sign = sign;
        int carry = 0;
        for (int x : digits) {
            carry += x * d;
            out.digits.push_back(carry % B);
            carry /= B;
        }
        if (carry) out.digits.push_back(carry);
        return out;
    }

public:
    Int(int value = 0) {
        int64_t amount = value;
        if (amount < 0) { sign = -1; amount = -amount; }
        else if (amount) sign = 1;
        while (amount) { digits.push_back(amount % B); amount /= B; }
    }
    explicit Int(const string& s) {
        size_t start = s[0] == '-' || s[0] == '+';
        sign = s[0] == '-' ? -1 : 1;
        for (size_t end = s.size(); end > start;) {
            size_t first = end - start > 4 ? end - 4 : start;
            digits.push_back(stoi(s.substr(first, end - first)));
            end = first;
        }
        trim();
    }
    explicit operator bool() const { return sign != 0; }
    Int abs() const { Int a = *this; if (a.sign < 0) a.sign = 1; return a; }
    bool unit() const { return digits.size() == 1 && digits[0] == 1; }
    Int operator-() const { Int a = *this; a.sign = -a.sign; return a; }

    friend Int operator+(const Int& a, const Int& b) {
        if (!a) return b;
        if (!b) return a;
        if (a.sign != b.sign)
            return compare_abs(a, b) >= 0 ? subtract_abs(a, b) : subtract_abs(b, a);
        Int out;
        out.sign = a.sign;
        int carry = 0;
        for (size_t i = 0; i < max(a.digits.size(), b.digits.size()) || carry; ++i) {
            carry += (i < a.digits.size() ? a.digits[i] : 0) + (i < b.digits.size() ? b.digits[i] : 0);
            out.digits.push_back(carry % B);
            carry /= B;
        }
        return out;
    }
    friend Int operator-(const Int& a, const Int& b) { return a + (-b); }
    friend Int operator*(const Int& a, const Int& b) {
        if (!a || !b) return {};
        Int out;
        out.sign = a.sign * b.sign;
        out.digits.resize(a.digits.size() + b.digits.size());
        for (size_t i = 0; i < a.digits.size(); ++i) {
            int carry = 0;
            for (size_t j = 0; j < b.digits.size() || carry; ++j) {
                carry += out.digits[i + j] + (j < b.digits.size() ? a.digits[i] * b.digits[j] : 0);
                out.digits[i + j] = carry % B;
                carry /= B;
            }
        }
        out.trim();
        return out;
    }

    friend pair<Int, Int> divmod(const Int& a, const Int& b) {
        if (!b) throw runtime_error("Division by zero");
        Int q, r;
        q.digits.resize(a.digits.size());
        q.sign = a.sign * b.sign;
        if (b.digits.size() == 1) {
            int remainder = 0, d = b.digits[0];
            for (size_t i = a.digits.size(); i-- > 0;) {
                remainder = remainder * B + a.digits[i];
                q.digits[i] = remainder / d;
                remainder %= d;
            }
            r = Int(remainder);
        } else {
            auto divisor = b.abs();
            for (size_t i = a.digits.size(); i-- > 0;) {
                r.digits.insert(r.digits.begin(), a.digits[i]);
                r.sign = 1;
                r.trim();
                int lo = 0, hi = B;
                while (lo + 1 < hi) {
                    int mid = (lo + hi) / 2;
                    if (compare_abs(divisor.times_digit(mid), r) <= 0) lo = mid;
                    else hi = mid;
                }
                q.digits[i] = lo;
                if (lo) r = subtract_abs(r, divisor.times_digit(lo));
            }
        }
        q.trim();
        if (r) r.sign = a.sign;
        return {q, r};
    }

    friend Int gcd(Int a, Int b) {
        a = a.abs(); b = b.abs();
        while (b && !b.unit()) {
            Int r = divmod(a, b).second;
            a = move(b);
            b = move(r);
        }
        return b ? b : a;
    }
    friend ostream& operator<<(ostream& out, const Int& a) {
        if (!a) return out << 0;
        if (a.sign < 0) out << '-';
        out << a.digits.back();
        for (size_t i = a.digits.size() - 1; i-- > 0;)
            out << setw(4) << setfill('0') << a.digits[i];
        return out;
    }
};

template <typename K>
struct Equation {
    map<K, Int> terms;
    Int x, y;
    void add(const K& key, const Int& amount) {
        Int value = terms[key] + amount;
        if (value) terms[key] = move(value);
        else terms.erase(key);
    }
};

vector<Equation<string>> parse(istream& input) {
    const regex fixed(R"(([A-Z]+) is at ([+-]?\d+),([+-]?\d+))");
    const regex offset(R"(([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+))");
    const regex mid(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");
    vector<Equation<string>> rows;
    for (string line; getline(input, line);) {
        auto start = line.find_first_not_of(" \r\t");
        if (start == string::npos) continue;
        line = line.substr(start, line.find_last_not_of(" \r\t") - start + 1);
        smatch m;
        Equation<string> row;
        if (regex_match(line, m, fixed)) {
            row.add(m[1], 1);
            row.x = Int(m[2]); row.y = Int(m[3]);
        } else if (regex_match(line, m, offset)) {
            row.add(m[1], 1); row.add(m[4], -1);
            row.x = Int(m[2]); row.y = Int(m[3]);
        } else if (regex_match(line, m, mid)) {
            row.add(m[1], 2); row.add(m[2], -1); row.add(m[3], -1);
        } else throw runtime_error("Unrecognized instruction: " + line);
        rows.push_back(move(row));
    }
    return rows;
}

pair<Int, Int> solve(istream& input) {
    auto raw = parse(input);
    map<string, vector<size_t>> uses;
    for (size_t i = 0; i < raw.size(); ++i)
        for (auto& [name, _] : raw[i].terms) uses[name].push_back(i);

    // Only equations in the target's connected component can constrain it.
    set<string> names{target_name};
    vector<string> pending{target_name};
    vector<size_t> chosen;
    vector<bool> seen(raw.size());
    for (size_t j = 0; j < pending.size(); ++j) {
        for (size_t i : uses[pending[j]]) {
            if (seen[i]) continue;
            seen[i] = true;
            chosen.push_back(i);
            for (auto& [name, _] : raw[i].terms)
                if (names.insert(name).second) pending.push_back(name);
        }
    }
    pending.erase(pending.begin());
    sort(pending.begin(), pending.end(), [&](const string& a, const string& b) {
        return make_pair(uses[a].size(), a) < make_pair(uses[b].size(), b);
    });
    pending.push_back(target_name);
    map<string, size_t> ids;
    for (size_t i = 0; i < pending.size(); ++i) ids[pending[i]] = i;
    size_t target = ids[target_name];
    sort(chosen.begin(), chosen.end(), [&](size_t a, size_t b) {
        return make_pair(raw[a].terms.size(), a) < make_pair(raw[b].terms.size(), b);
    });

    map<size_t, Equation<size_t>> pivots;
    for (size_t i : chosen) {
        Equation<size_t> row;
        row.x = raw[i].x; row.y = raw[i].y;
        for (auto& [name, c] : raw[i].terms) row.terms.emplace(ids[name], c);
        bool stored = false;
        while (!row.terms.empty()) {
            size_t col = row.terms.begin()->first;
            auto pos = pivots.find(col);
            if (pos == pivots.end()) {
                pivots.emplace(col, move(row));
                stored = true;
                break;
            }
            const auto& base = pos->second;
            Int a = base.terms.begin()->second, b = row.terms.begin()->second;
            Int g = gcd(a, b);
            a = divmod(a, g).first; b = divmod(b, g).first;
            // Cross-multiply and divide by a common factor; no rounding.
            for (auto& [_, c] : row.terms) c = a * c;
            for (auto& [v, c] : base.terms) row.add(v, -(b * c));
            row.x = a * row.x - b * base.x;
            row.y = a * row.y - b * base.y;
            g = gcd(row.x, row.y);
            for (auto& [_, c] : row.terms) {
                if (g.unit()) break;
                g = gcd(g, c);
            }
            if (g && !g.unit()) {
                for (auto& [_, c] : row.terms) c = divmod(c, g).first;
                row.x = divmod(row.x, g).first; row.y = divmod(row.y, g).first;
            }
        }
        if (!stored && (row.x || row.y)) throw runtime_error("Inconsistent location instructions");
    }
    if (!pivots.count(target)) throw runtime_error("No unique position for " + target_name);
    const auto& row = pivots.at(target);
    auto [x, rx] = divmod(row.x, row.terms.at(target));
    auto [y, ry] = divmod(row.y, row.terms.at(target));
    if (rx || ry) throw runtime_error("Expected integral target coordinates");
    return {x, y};
}

int main(int argc, char** argv) {
    try {
        ifstream input(argc > 1 ? argv[1] : "input.txt");
        if (!input) throw runtime_error("Unable to open the input file");
        auto [x, y] = solve(input);
        cout << x << ',' << y << '\n';
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
