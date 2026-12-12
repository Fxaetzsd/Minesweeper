#include "game.hpp"

namespace Minesweeper{
    Game::Game(const int i_w, const int i_h, const int i_mine_num, const int i_seed = rd()) : w(i_w), h(i_h), mine_num(i_mine_num), seed(i_seed) {
        scc(SDL_CreateWindowAndRenderer(
            (PROJECT + VERSION).c_str(), 
            w * G + 2 * GB, 
            h * G + 3 * GB + GM, 
            NULL, 
            &sdlw, &sdlr)
        );
        b = Board(w, h, mine_num, seed);
        r = Renderer(b, sdlw, sdlr);
    }
    Game::~Game(void){
        SDL_DestroyWindow(sdlw);
        SDL_DestroyRenderer(sdlr);
    }
}