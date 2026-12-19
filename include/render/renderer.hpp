#pragma once

#include <string>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "core/board.hpp"

namespace Minesweeper{
    inline constexpr int G = 30; // gap for single cell
    inline constexpr int GM = 35; // gap for menu
    inline constexpr int GB = 5; // gap for border
    inline constexpr SDL_Color MENU = {190, 190, 190}; // color for menu
    inline constexpr SDL_Color BK = {245, 245, 245}; // color for background

    inline bool error = false;

    inline void scc(bool code){
        if (!code){
            SDL_Log("SDL ERROR: %s", SDL_GetError());
            error = true;
        }
    }
    template<typename T>
    inline T* scp(T* ptr){
        if (ptr == nullptr){
            SDL_Log("SDL ERROR: %s", SDL_GetError());
            error = true;
        }
        return ptr;
    }
    Pos pos_convert(const float x, const float y); // real pos to logic pos
    Pos pos_convert(const int x, const int y); // logic pos to real pos
    int real_w(const int i_w);
    int real_h(const int i_h);

    class Renderer{
        private:
        Board b; // linking board
        SDL_Window* sdlw;
        SDL_Renderer* sdlr;
        
        public:
        Renderer(void) = default;
        Renderer(Board i_b, SDL_Window* i_sdlw, SDL_Renderer* i_sdlr);
        void draw_cell(const Pos& i_p, const int n) const;
        void draw_menu(void) const;
        void draw_init_state(void) const;
    };
}