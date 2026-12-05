// 2016 Day 10 Part 1: Balance Bots
// Original story: https://adventofcode.com/2016/day/10
// Problem: Identify bot comparing chips 17 and 61.
// Approach: Queue bots with two chips; distribute lower/higher to configured destinations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

#include <algorithm>
#include <array>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

constexpr int PART = 1;
struct Destination { bool bot; int id; };

int main(int argc, char** argv) {
    int want_low=17, want_high=61;
    if (argc != 1) {
        if (argc != 4 || std::string(argv[1]) != "--chips")
            throw std::runtime_error("Use --chips low high to choose sample values");
        want_low=std::stoi(argv[2]); want_high=std::stoi(argv[3]);
        if (want_low>want_high) std::swap(want_low,want_high);
    }
    std::ifstream in("input.txt");
    if (!in) throw std::runtime_error("Cannot open input.txt");
    const std::regex value_rule(R"(value (\d+) goes to bot (\d+))");
    const std::regex route_rule(R"(bot (\d+) gives low to (bot|output) (\d+) and high to (bot|output) (\d+))");
    std::map<int,std::vector<int>> bots, outputs;
    std::map<int,std::array<Destination,2>> routes;
    for (std::string line; std::getline(in,line); ) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        if (line.empty()) continue;
        std::smatch m;
        if (std::regex_match(line,m,value_rule)) {
            bots[std::stoi(m[2])].push_back(std::stoi(m[1]));
        } else if (std::regex_match(line,m,route_rule)) {
            routes[std::stoi(m[1])] = {{{m[2]=="bot",std::stoi(m[3])},{m[4]=="bot",std::stoi(m[5])}}};
        } else {
            throw std::runtime_error("Unrecognized instruction: "+line);
        }
    }
    std::deque<int> ready;
    for (const auto& [id, chips]: bots) if (chips.size()>=2) ready.push_back(id);
    while (!ready.empty()) {
        int id=ready.front(); ready.pop_front();
        auto& held=bots[id];
        if (held.size()!=2 || !routes.count(id)) throw std::runtime_error("Invalid ready bot");
        std::array<int,2> chips{std::min(held[0],held[1]),std::max(held[0],held[1])};
        if (PART==1 && chips[0]==want_low && chips[1]==want_high) { std::cout<<id<<'\n'; return 0; }
        held.clear();
        for (int i=0; i<2; ++i) {
            auto to=routes.at(id)[i];
            auto& bin=(to.bot?bots:outputs)[to.id];
            bin.push_back(chips[i]);
            if (to.bot && bin.size()==2) ready.push_back(to.id);
        }
    }
    if (PART==1) throw std::runtime_error("No bot compared the requested chips");
    long long answer=1;
    for (int i=0; i<3; ++i) {
        if (outputs[i].size()!=1) throw std::runtime_error("Outputs 0, 1 and 2 need exactly one chip");
        answer*=outputs[i][0];
    }
    std::cout<<answer<<'\n';
}
