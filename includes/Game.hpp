#ifndef GAME_HPP
#define GAME_HPP

    #include <SDL3/SDL.h>
    #include <SDL3_ttf/SDL_ttf.h>
    #include <SDL3_mixer/SDL_mixer.h>
    #include <string>
    #include "Definitions.hpp"
    #include "Constantes.hpp"
    #include "Start_menu.hpp"
    #include "Level.hpp"

class Game{
    
    private:
        SDL_Window * mWindow;
        SDL_Renderer * mRenderer;
        bool mloop = true;
        SDL_Event mE;
        int mState = ETAT::LOADING;
        int mGameState = IN_GAME_STATE::BEFORE_LEVEL;
        std::string mChargement = "";
        //Variables delta time
        double mFrequence = 0;
        Uint64 mPreviousFrame = 0;
        Uint64 mNow = 0;
        float mDelta = 0.f;
        float mLastDt = 0.f;
        //Pour chargement 
        SDL_Surface * mSurface;
        SDL_Texture * mStartMenuTexture;
        TTF_Font * mFont = NULL;
        
        //Menu de démarrage
        Start_menu mStartMenu;
        
        //Le Game
        Level mLevel;
    
    public : 
        Game();
        void run();
        void update();
        void render();
        void manageEvents();
        void getDt();
        void loadAllRessources();
        void init();
        ~Game();
    
};

#endif // GAME_HPP
