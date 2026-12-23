#ifndef LEVEL_HPP
#define LEVEL_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Constantes.hpp"
#include "Definitions.hpp"
#include "nlohmann/json.hpp"
#include <map>
#include <string>
#include <fstream>

class Level{
    
    private : 
        int mlevel = 0;
        SDL_Renderer * mRenderer;
        SDL_Surface * mIntroSurface = NULL;
        SDL_Texture * mIntroTexture = NULL;
        nlohmann::json mContentLevels = NULL;
        struct levelDetails{
            int enemies, meteors, waves_time, gain, lifes;
            std::string presentation;
        };
        
        std::map<int , levelDetails >mlevelsDetails;
        TTF_Font * mFont = NULL;
        SDL_Surface * mPresentationSurface = NULL;
        SDL_Texture * mPresentationTexture = NULL;
    
    public : 
    Level();
    void loadLevelAssets(SDL_Renderer * renderer);
    void playLevel();
    void showEndGameScreen();
    void updateMissionScreen(float dt);
    void renderMissionScreen();
    void updatePlayLevel(float dt);
    void renderPlayLevel();
    void updateEndScreen(float dt);
    void renderEndscreen();    
    ~Level();
    
};

#endif // LEVEL_HPP
