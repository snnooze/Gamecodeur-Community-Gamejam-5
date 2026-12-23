#include "Game.hpp"

Game::Game()
{

    mState = ETAT::LOADING;

    //Initialisation de la librairie
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Init failed : %s" , SDL_GetError() );
        
        return;
    }
    
    if(!TTF_Init())
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "TTF loading Failed : %s" , SDL_GetError() );
        
        return;
    }
    
    if(!MIX_Init())
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "MIXER loading Failed : %s" , SDL_GetError() );
        
        return;
    }
    
    //Création de la fenêtre
    mWindow = SDL_CreateWindow(GAME_NAME, GAME_WINDOW_WIDTH, GAME_WINDOW_HEIGHT, 0);
    
    if(mWindow == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "CreateWindow failed : %s" , SDL_GetError() );
        
        return;
    }
    
    //Création du renderer
    mRenderer = SDL_CreateRenderer(mWindow, NULL);
    
    if(mRenderer == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Create Renderer Failed : %s" , SDL_GetError() );
        
        return;
    }
    
    SDL_SetRenderDrawBlendMode(mRenderer, SDL_BLENDMODE_BLEND);
    
    SDL_SetRenderVSync(mRenderer, 1);
    //Initialisation de la graine random
    SDL_srand(SDL_GetPerformanceCounter());
    
}

void Game::run()
{
    while(mloop)
    {
        // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "LOOP Tourne");
        update();
        // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "--UPDATE --");
        render();
        // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "--RENDER --");
    }
}

void Game::manageEvents()
{
    while(SDL_PollEvent(&mE))
    {
        switch (mE.type) {
        case SDL_EVENT_QUIT:
            mloop = false;
            return;
            break;
        case SDL_EVENT_KEY_DOWN : 
            switch(mState)
            {
                case ETAT::START_MENU:
                    switch(mE.key.key)
                    {
                        case SDLK_SPACE:
                        mState = ETAT::IN_GAME;
                        mGameState = IN_GAME_STATE::BEFORE_LEVEL;
                        break;
                        default : 
                        break;
                    }
                break;
                case ETAT::IN_GAME:
                    switch(mGameState)
                    {
                        case IN_GAME_STATE::BEFORE_LEVEL:
                        break;
                        case IN_GAME_STATE::LEVEL:
                        break;
                        case IN_GAME_STATE::END_LEVEL:
                        break;
                        default:
                        break;
                    }

                break;
                case ETAT::END_GAME:
                break;
                case ETAT::PAUSE:
                break;
                default : 
                break;
            }

        break;
        default:
            break;
        }
    }
}

void Game::getDt()
{
    mFrequence = SDL_GetPerformanceFrequency();
    mNow = SDL_GetPerformanceCounter();
    mDelta = (float) (mNow - mLastDt) / (float) mFrequence; //Calcul du delta time

    mLastDt = mNow; //Pour le prochain tour


}

void Game::update()
{
    getDt();
    manageEvents();
    
    switch(mState) 
    {
        case ETAT::LOADING:
        {
            //TODO Charge les ressources
            loadAllRessources();
            std::string message = "Press space to play...";
            mStartMenu.addMessage(mRenderer, message , mFont);
            //Puis démarre
            mState = ETAT::START_MENU;
        }
        break;
        case ETAT::START_MENU:
        {
            //TODO Affiche les commandes pour démarrer le jeu
            SDL_FRect  dest = {0};
            dest.x = GAME_WINDOW_WIDTH/2.f;
            dest.y = (GAME_WINDOW_HEIGHT/3)*2.f;
            dest.w = GAME_WINDOW_WIDTH/2.f;
            dest.h = 18.f;
            mStartMenu.update(mDelta, dest);
         }   
        break;
        case ETAT::IN_GAME:
        break;
        switch(mGameState)
        {
            case IN_GAME_STATE::BEFORE_LEVEL:
                mLevel.updateMissionScreen(mDelta);
            break;
            case IN_GAME_STATE::LEVEL:
                mLevel.updatePlayLevel(mDelta);
            break;
            case IN_GAME_STATE::END_LEVEL:
                mLevel.updateEndScreen(mDelta);
            break;
            default:
            break;
        }
        case ETAT::END_GAME:
        break;
        case ETAT::PAUSE:
        break;
        default : 
        break;
    }
    
}

void Game::loadAllRessources()
{
    mChargement = "Chargement en cours...";    
    //Charge les Images Fixes
    mSurface = SDL_LoadPNG(GAME_IMAGES_START_MENU);
    
    if(mSurface == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Start menu image Failed : %s", SDL_GetError());
        mloop = false;
    }
    
    mStartMenuTexture = SDL_CreateTextureFromSurface(mRenderer, mSurface);
    
    if(mStartMenuTexture == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Start menu Texture Failed : %s", SDL_GetError());
        mloop = false;
    }
    
    //Charge les sprites
    
    //Charge les fonts
    mFont = TTF_OpenFont(GAME_FONT_FILE, 24.f);
    if(mFont == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Font loading Failed : %s", SDL_GetError());
        mloop = false;
    }
    
    //Charge les audios
    
    
    mLevel.loadLevelAssets(mRenderer);
    // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "FIN LOAD RESSOURCES --");
}

void Game::render()
{
    SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(mRenderer);
    
    switch(mState)
    {
        case ETAT::LOADING:
        {
            SDL_SetRenderDrawColor(mRenderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
            SDL_RenderDebugText(mRenderer, 10, GAME_WINDOW_HEIGHT - 16, mChargement.c_str());
        }
        break;
        case ETAT::START_MENU:
        {
            // SDL_FRect sourceRect = {0,0,NULL, NULL};
            SDL_FRect destRect = {0,0, GAME_WINDOW_WIDTH, GAME_WINDOW_HEIGHT};
            if(!SDL_RenderTexture(mRenderer, mStartMenuTexture, NULL, &destRect))
            {
                SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Start menu Texture Failed : %s", SDL_GetError());
                mloop = false;
            }
            
            mStartMenu.render();
        }
        break;
        case ETAT::IN_GAME:
            switch(mGameState)
            {
                case IN_GAME_STATE::BEFORE_LEVEL:
                    mLevel.renderMissionScreen();
                break;
                case IN_GAME_STATE::LEVEL:
                    mLevel.renderPlayLevel();
                break;
                case IN_GAME_STATE::END_LEVEL:
                    mLevel.renderEndscreen();
                break;
                default:
                break;
            }
        break;
        case ETAT::END_GAME:
        break;
        case ETAT::PAUSE:
        break;
        default : 
        break;
    }
    
    SDL_RenderPresent(mRenderer);
}

Game::~Game()
{
    if(mFont!= NULL)
    {
        TTF_CloseFont(mFont);
        mFont = NULL;
    }
    SDL_DestroySurface(mSurface);
    SDL_DestroyTexture(mStartMenuTexture);
    SDL_DestroyRenderer(mRenderer);
    SDL_DestroyWindow(mWindow);
    MIX_Quit();
    TTF_Quit();
    SDL_Quit();
}