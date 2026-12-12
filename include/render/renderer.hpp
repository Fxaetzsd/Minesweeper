#pragma once

#include <string>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "core/board.hpp"

namespace Minesweeper{
    inline constexpr int G = 10; // gap for single cell
    inline constexpr int GM = 15; // gap for menu
    inline constexpr int GB = 5; // gap for border
    inline constexpr SDL_Color B = {10, 10, 10}; // color for border
    inline constexpr SDL_Color BK = {245, 245, 245}; // color for background

    void scc(int code){
        if (code < 0){
            SDL_Log("SDL ERROR: ", SDL_GetError());
            exit(1);
        }
    }
    template<typename T>
    T* scp(T* ptr){
        if (ptr == nullptr){
            SDL_Log("SDL ERROR: ", SDL_GetError());
            exit(1);
        }
    }

    class Renderer{
        private:
        Board b; // linking board
        SDL_Window* sdlw;
        SDL_Renderer* sdlr;
        Pos pos_convert(const float x, const float y) const; // real pos to logic pos
        Pos pos_convert(const int x, const int y) const; // logic pos to real pos

        public:
        Renderer(void) = default;
        Renderer(Board i_b, SDL_Window* i_sdlw, SDL_Renderer* i_sdlr);
        void draw_cell(const Pos& i_p, const int n) const;
        void draw_menu(void) const;
        void draw_init_state(void) const;
    };
}