// #include "../../include/core/pos.hpp"
#include "core/pos.hpp"

namespace Minesweeper{
    Pos::Pos(const int i_x, const int i_y) : x(i_x), y(i_y){}
    Pos Pos::operator+(const Pos& other) const{
        return Pos(x + other.x, y + other.y);
    }
    void Pos::operator+=(const Pos& other){
        *this = *this + other;
    }
}