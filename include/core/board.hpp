#include <vector>

#include "pos.hpp"

namespace Minesweeper{
    enum cell_state {OPEN, CLOSE, FLAG};

    class Board{
        private:
        int w;
        int h;
        std::vector<std::vector<cell_state>> vvcs;
        
        public:
        Board(const int i_w, const int i_h);
        int get_w(void) const;
        int get_h(void) const;
        void modify_vvcs(const Pos& i_p, const cell_state i_cs);
    };
}