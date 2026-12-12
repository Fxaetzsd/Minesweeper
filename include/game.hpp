#pragma once

#define SDL_MAIN_USE_CALLBACK 1

#include <SDL3/SDL_main.h>

#include "render/renderer.hpp"

namespace Minesweeper{
    inline constexpr std::string PROJECT = "Minesweeper";
    inline constexpr std::string VERSION = "0.0.1";
    inline constexpr int INIT_W = 9; // logic width
    inline constexpr int INIT_H = 9; // logic hight
    inline constexpr int INIT_MINE_NUM = 10;

    inline std::random_device rd;
    
    class Game {
        private:
        SDL_Window* sdlw = nullptr;
        SDL_Renderer* sdlr = nullptr;
        Board b;
        Renderer r;
        int w;
        int h;
        int mine_num;
        int seed;

        public:
        Game(const int i_w, const int i_h, const int i_mine_num, const int i_seed = rd());
        ~Game(void);
    };
}