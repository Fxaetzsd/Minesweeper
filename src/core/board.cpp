#include "../../include/core/board.hpp"

namespace Minesweeper{
    Board::Board(const int i_w, const int i_h) : w(i_w), h(i_h){}
    int Board::get_w(void) const{
        return w;
    }
    int Board::get_h(void) const{
        return h;
    }
    void Board::modify_vvcs(const Pos& i_p, const cell_state i_cs){
        vvcs[i_p.y][i_p.x] = i_cs;
    }
}