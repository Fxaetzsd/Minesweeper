#pragma once

#include <vector>
#include <random>
#include <algorithm>

#include "pos.hpp"

namespace Minesweeper{
    enum cell_state {OPEN, CLOSE, FLAG};

    inline std::vector<Pos> direction{
        Pos(-1, -1), Pos(0, -1), Pos(1, -1),
        Pos(-1, 0), Pos(1, 0),
        Pos(-1, 1), Pos(0, 1), Pos(1, 1)
    };

    class Board{
        private:
        int w;
        int h;
        int mine_num;
        int seed;
        std::vector<std::vector<cell_state>> vvcs;
        std::vector<std::vector<int>> vvak;
        std::vector<Pos> mine_pos;
        
        public:
        Board(void) = default;
        Board(const int i_w, const int i_h, const int i_mine_num, const int i_seed);
        int get_w(void) const;
        int get_h(void) const;
        std::vector<std::vector<int>> get_vvak(void) const;
        std::vector<std::vector<cell_state>> get_vvcs(void) const;
        void modify_vvcs(const Pos& i_p, const cell_state i_cs);
        bool is_out_of_range(const Pos& i_p) const;
        void rand_board(void);
        std::vector<Pos> get_around_pos(const Pos& i_p) const;
        std::vector<Pos> unfold(Pos i_p);
    };
}