// 2015 Day 12 Part 2: JSAbacusFramework.io
// Original story: https://adventofcode.com/2015/day/12
// Problem: Ignore any object containing a value red.
// Approach: Return zero for such dictionaries; still traverse arrays.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <cctype>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

struct Value { long long sum; bool red = false; };

class Reader {
    std::string text;
    std::size_t pos = 0;
    void space() {
        while (pos < text.size() && std::isspace(static_cast<unsigned char>(text[pos]))) ++pos;
    }
    bool consume(char ch) {
        space();
        if (pos < text.size() && text[pos] == ch) { ++pos; return true; }
        return false;
    }
    void require(char ch) {
        if (!consume(ch)) throw std::runtime_error("Unexpected JSON delimiter");
    }
    std::string string_value() {
        require('"');
        std::string out;
        while (pos < text.size()) {
            char ch = text[pos++];
            if (ch == '"') return out;
            if (ch != '\\') { out += ch; continue; }
            char esc = text.at(pos++);
            if (esc == 'u') {
                unsigned int value = std::stoul(text.substr(pos, 4), nullptr, 16);
                pos += 4;
                // Only equality with an ASCII word is relevant to this puzzle.
                out += value < 128 ? static_cast<char>(value) : '\x7f';
            } else {
                switch (esc) {
                    case 'b': out += '\b'; break;
                    case 'f': out += '\f'; break;
                    case 'n': out += '\n'; break;
                    case 'r': out += '\r'; break;
                    case 't': out += '\t'; break;
                    default: out += esc; break;
                }
            }
        }
        throw std::runtime_error("Unterminated JSON string");
    }
public:
    explicit Reader(std::string s) : text(s) {}
    Value value() {
        space();
        char ch = text.at(pos);
        if (ch == '"') return {0, string_value() == "red"};
        if (consume('[')) {
            long long sum = 0;
            if (!consume(']')) {
                do { sum += value().sum; } while (consume(','));
                require(']');
            }
            return {sum};
        }
        if (consume('{')) {
            long long sum = 0;
            bool red = false;
            if (!consume('}')) {
                do {
                    string_value();
                    require(':');
                    Value item = value();
                    red = red || item.red;
                    sum += item.sum;
                } while (consume(','));
                require('}');
            }
            return {true && red ? 0 : sum};
        }
        for (const std::string literal : {"null", "true", "false"}) {
            if (text.compare(pos, literal.size(), literal) == 0) {
                pos += literal.size();
                return {0};
            }
        }
        std::size_t length = 0;
        long long number = std::stoll(text.substr(pos), &length);
        pos += length;
        return {number};
    }
};

int main() {
    std::ifstream input("input.txt");
    const std::string text((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    std::cout << Reader(text).value().sum << '\n';
}
