#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "core/board.hpp"
#include "render/renderer.hpp"

using namespace Minesweeper;

enum game_state {
    CONTINUE,
    QUIT,
    WIN,
    FAIL
};

inline std::random_device rd;
inline constexpr int INIT_W = 9;
inline constexpr int INIT_H = 9;
inline constexpr int INIT_MINE_NUM = 10;

inline const std::string PROJECT = "Minesweeper";
inline const std::string VERSION = "0.0.3";


using Appstate = struct{
    SDL_Window* sdlw;
    SDL_Renderer* sdlr;
    int w;
    int h;
    int mine_num;
    int seed;
    game_state gs;
    bool first; // the first time after init
    SDL_Texture* dr; // dirty rect
    std::vector<Pos> drs;
    Board b;
    Renderer r;
};

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]){
    scc(SDL_Init(SDL_INIT_VIDEO));
    if (error) return SDL_APP_FAILURE;
    SDL_Window* sdlw = nullptr;
    SDL_Renderer* sdlr = nullptr;
    scc(SDL_CreateWindowAndRenderer((PROJECT + VERSION).c_str(), real_w(INIT_W), real_h(INIT_H), 0, &sdlw, &sdlr));
    if (error) return SDL_APP_FAILURE;
    auto* a = new Appstate;
    a->sdlw = sdlw;
    a->sdlr = sdlr;
    a->w = INIT_W;
    a->h = INIT_H;
    a->mine_num = INIT_MINE_NUM;
    a->seed = rd();
    a->gs = game_state::CONTINUE;
    a->first = true;
    a->dr = nullptr;
    a->drs = {};
    a->b = Board(a->w, a->h, a->mine_num, a->seed);
    a->r = Renderer(a->b, sdlw, sdlr);
    scc(SDL_SetWindowResizable(a->sdlw, false));
    
    *appstate = a;
    
    return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event){
    auto* a = static_cast<Appstate*>(appstate);
    if (event->type == SDL_EVENT_QUIT){
        return SDL_APP_SUCCESS;
    }
    else if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN){
        auto p = pos_convert(event->button.x, event->button.y);
        if (a->b.is_out_of_range(p))
            return SDL_APP_CONTINUE;
        a->drs = a->b.unfold(std::move(p));
    }

    return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppIterate(void* appstate){
    auto* a = static_cast<Appstate*>(appstate);
    if (a->first){
        a->r.draw_init_state();
        a->dr = scp(SDL_CreateTexture(a->sdlr, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, real_w(a->w), real_h(a->h)));
        if (error) return SDL_APP_FAILURE;
        a->first = false;
    }
    SDL_SetRenderTarget(a->sdlr, a->dr);
    for (auto p : a->drs){
        auto np = pos_convert(p.x, p.y);
        switch(a->b.get_vvcs()[p.y][p.x]){
            case cell_state::FLAG:{
                a->r.draw_cell(np, 11);
                break;
            }
            case cell_state::OPEN:{
                a->r.draw_cell(np, a->b.get_vvak()[p.y][p.x]);
                break;
            }
            default:
                break;
        }
    }
    scc(SDL_SetRenderTarget(a->sdlr, NULL));
    if (error) return SDL_APP_FAILURE;
    scc(SDL_RenderTexture(a->sdlr, a->dr, NULL, NULL));
    if (error) return SDL_APP_FAILURE;
    scc(SDL_RenderPresent(a->sdlr));
    if (error) return SDL_APP_FAILURE;

    a->drs.clear();

    return SDL_APP_CONTINUE;
}
void SDL_AppQuit(void* appstate, SDL_AppResult result){
    auto* a = static_cast<Appstate*>(appstate);
    if (a != nullptr){
        SDL_DestroyWindow(a->sdlw);
        SDL_DestroyRenderer(a->sdlr);
        SDL_DestroyTexture(a->dr);
        delete a;
    }
}