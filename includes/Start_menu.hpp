#ifndef START_MENU_HPP
#define START_MENU_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class Start_menu{
    
    private : 
    SDL_Renderer * mRenderer;
    TTF_Font * mFont;
    SDL_Surface * mSurface;
    SDL_Texture * mTexture;
    SDL_FRect mPosA = {0};
    
    
    public : 
    Start_menu();
    void addMessage(SDL_Renderer * renderer, std::string &message, TTF_Font * font);
    void update(float &dt, SDL_FRect  pos);
    void render();
    ~Start_menu();
    
};

#endif // START_MENU_HPP
