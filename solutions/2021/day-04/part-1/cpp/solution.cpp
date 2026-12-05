// 2021 Day 4 Part 1: Giant Squid
// Original story: https://adventofcode.com/2021/day/4
// Problem: Find score of first winning bingo board.
// Approach: Mark called numbers, detect complete rows/columns, multiply unmarked sum by call.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

constexpr int PART = 1;
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstdint>

int main() {
    std::ifstream in("input.txt");
    std::string header;
    if (!std::getline(in, header)) throw std::runtime_error("Missing draws");
    std::istringstream ds(header);
    std::vector<long long> calls;
    std::string tok;
    while(std::getline(ds,tok,',')) calls.push_back(std::stoll(tok));
    std::vector<std::array<long long,25>> boards;
    std::array<long long,25> board{};
    while (in >> board[0]) {
        for (int i=1;i<25;++i) if (!(in>>board[i])) throw std::runtime_error("Incomplete board");
        boards.push_back(board);
    }
    std::array<std::uint32_t,10> winners{};
    for (unsigned i=0;i<5;++i) {
        winners[i]=31u<<(5*i);
        for(unsigned r=0;r<5;++r) winners[5+i] |= 1u<<(5*r+i);
    }
    std::vector<std::uint32_t> marks(boards.size());
    std::vector<bool> won(boards.size());
    auto remaining=boards.size();
    // Ties on custom inputs are broken in board order.
    for (auto call:calls) for (std::size_t i=0;i<boards.size();++i) {
        if (won[i]) continue;
        for (unsigned j=0;j<25;++j) if(boards[i][j]==call) marks[i]|=1u<<j;
        bool win=false;
        for (auto m:winners) win=win||((marks[i]&m)==m);
        if (win) {
            won[i]=true;--remaining;
            if (PART==1||remaining==0) {
                long long unmarked=0;
                for (unsigned j=0;j<25;++j) if (!(marks[i]&(1u<<j))) unmarked+=boards[i][j];
                std::cout << call*unmarked << '\n';
                return 0;
            }
        }
    }
    throw std::runtime_error("No requested winning board after all draws");
}
