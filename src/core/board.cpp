#include "core/board.hpp"

namespace Minesweeper{
    Board::Board(const int i_w, const int i_h, const int i_mine_num, const int i_seed) : w(i_w), h(i_h), mine_num(i_mine_num), seed(i_seed){
        vvcs = std::vector<std::vector<cell_state>>(h, std::vector<cell_state>(w, cell_state::CLOSE));
        vvak = std::vector<std::vector<int>>(h, std::vector<int>(w, 0));
        rand_board();
    }
    int Board::get_w(void) const{
        return w;
    }
    int Board::get_h(void) const{
        return h;
    }
    std::vector<std::vector<int>> Board::get_vvak(void) const{
        return vvak;
    }
    std::vector<std::vector<cell_state>> Board::get_vvcs(void) const{
        return vvcs;
    }
    void Board::modify_vvcs(const Pos& i_p, const cell_state i_cs){
        vvcs[i_p.y][i_p.x] = i_cs;
    }
    bool Board::is_out_of_range(const Pos& i_p) const{
        return (i_p.x < 0 || i_p.x >= w || i_p.y < 0 || i_p.y >= h);
    }
    void Board::rand_board(void){
        std::mt19937_64 rand_gen(seed);
        std::vector<Pos> all_pos;
        for (int y = 0; y < h; y++){
            for (int x = 0; x < w; x++)
                all_pos.push_back(std::move(Pos(x, y)));
        }
        std::shuffle(all_pos.begin(), all_pos.end(), rand_gen);
        mine_pos = std::vector<Pos>(all_pos.begin(), all_pos.begin() + mine_num);
        for (const auto& n : mine_pos){
            vvak[n.y][n.x] = 9;
            for (const auto& j : get_around_pos(n)){
                if (vvak[j.y][j.x] == 9)
                    continue;
                vvak[j.y][j.x]++;
            }
        }
    }
    std::vector<Pos> Board::get_around_pos(const Pos& i_p) const{
        std::vector<Pos> res;
        for (auto n : direction){
            if (is_out_of_range(i_p + n))
                continue;
            res.push_back(std::move(i_p + n));
        }
        return res;
    }
    std::vector<Pos> Board::unfold(Pos i_p){
        std::vector<Pos> works;
        works.push_back(std::move(i_p));
        for (auto n : works){
            switch(vvcs[n.y][n.x]){
                case cell_state::CLOSE:{
                    if (vvak[n.y][n.x] == 0){
                        std::vector<Pos> v;
                        for (auto j : get_around_pos(i_p)){
                            if (vvcs[j.y][j.y] == cell_state::CLOSE)
                                v.push_back(std::move(j));
                        }
                        works.insert(works.end(), std::make_move_iterator(v.begin()), std::make_move_iterator(v.end()));
                    }
                    vvcs[n.y][n.x] = cell_state::OPEN;
                    break;
                }
                case cell_state::OPEN:{
                    int count = 0;
                    std::vector<Pos> v;
                    for (auto j : get_around_pos(n)){
                        if (vvcs[j.y][j.x] == cell_state::FLAG)
                            count++;
                        else if (vvcs[j.y][j.x] == cell_state::CLOSE)
                            v.push_back(std::move(j));
                        if (count == vvak[n.y][n.x])
                            break;
                    }
                    if (count >= vvak[n.y][n.x])
                        works.insert(works.end(), std::make_move_iterator(v.begin()), std::make_move_iterator(v.end()));
                    break;
                }
                default:
                    break;
            }
        }
        return works;
    }
}