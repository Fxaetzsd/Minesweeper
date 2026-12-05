#pragma once

namespace Minesweeper{
    class Pos{
        public:
        int x;
        int y;
        Pos(const int i_x, const int i_y);
        Pos operator+(const Pos& other) const;
        void operator+=(const Pos& other);
    };
}