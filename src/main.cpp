#include "game.hpp"

using namespace Minesweeper;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]){
    scc(SDL_Init(SDL_INIT_VIDEO));
    auto* game = new Game(INIT_W, INIT_H, INIT_MINE_NUM);
    *appstate = game;
    return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event){

}
SDL_AppResult SDL_AppIterate(void* appstate){

}
void SDL_AppQuit(void* appstate, SDL_AppResult result){
    auto* game = static_cast<Game*>(appstate);
    
}