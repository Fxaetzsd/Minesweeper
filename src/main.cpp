#include <iostream>

#include "../include/core/board.hpp"
#include "../include/core/pos.hpp"

using namespace Minesweeper;

void view_vv(const std::vector<std::vector<int>>& vv){
    for (const auto& r : vv){
        for (const int c : r)
            std::cout << c << ' ';
        std::cout << '\n';
    }
}

int main(void){
    Board b(9, 9, 10);
    view_vv(b.get_vvak());
    return 0;
}