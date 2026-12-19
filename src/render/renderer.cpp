#include "render/renderer.hpp"

namespace Minesweeper{
    Pos pos_convert(const float x, const float y){
        return Pos(static_cast<int>(x - 2 * GB) / G, static_cast<int>(y - 3 * GB - GM) / G);
    }
    Pos pos_convert(const int x, const int y){
        return Pos(x * G + GB, y * G + 2 * GB + GM);
    }
    int real_w(const int i_w){
        return i_w * G + 2 * GB;
    }
    int real_h(const int i_h){
        return i_h * G + 3 * GB + GM;
    }

    Renderer::Renderer(Board i_b, SDL_Window* i_sdlw, SDL_Renderer* i_sdlr) : b(i_b), sdlw(i_sdlw), sdlr(i_sdlr) {}
    void Renderer::draw_cell(const Pos& i_p, const int n) const{
        std::string path = "../img/";
        switch(n){
            case 0:
            path += "0.qoi";
            break;
            case 1:
            path += "1.qoi";
            break;
            case 2:
            path += "2.qoi";
            break;
            case 3:
            path += "3.qoi";
            break;
            case 4:
            path += "4.qoi";
            break;
            case 5:
            path += "5.qoi";
            break;
            case 6:
            path += "6.qoi";
            break;
            case 7:
            path += "7.qoi";
            break;
            case 8:
            path += "8.qoi";
            break;
            case 9:
            path += "boom.qoi";
            break;
            case 10:
            path += "cell.qoi";
            break;
            case 11:
            path += "flag.qoi";
            break;
            case 12:
            path += "win.qoi";
            break;
            case 13:
            path += "fail.qoi";
            break;
            case 14:
            path += "continue.qoi";
            break;
            default:
            break;
        }
        SDL_Texture* texture = scp(IMG_LoadTexture(sdlr, path.c_str()));
        SDL_FRect rect = {
            static_cast<float>(i_p.x),
            static_cast<float>(i_p.y),
            static_cast<float>(G),
            static_cast<float>(G),
        };
        scc(SDL_RenderTexture(sdlr, texture, nullptr, &rect));
        SDL_DestroyTexture(texture);
    }
    void Renderer::draw_menu(void) const{
        scc(SDL_SetRenderDrawColor(sdlr, MENU.r, MENU.g, MENU.b, MENU.a));
        SDL_FRect rect = {
            static_cast<float>(GB),
            static_cast<float>(GB),
            static_cast<float>(b.get_w() * G),
            static_cast<float>(GM),
        };
        scc(SDL_RenderFillRect(sdlr, &rect));
    }
    void Renderer::draw_init_state(void) const{
        scc(SDL_SetRenderDrawColor(sdlr, BK.r, BK.g, BK.b, BK.a));
        scc(SDL_RenderClear(sdlr));
        draw_menu();
        int w = b.get_w();
        int h = b.get_h();
        for (int y = 0; y < h; y++){
            for (int x = 0; x < w; x++){
                draw_cell(pos_convert(x, y), 10);
            }
        }
    }
}