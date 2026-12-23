#include "Level.hpp"

Level::Level()
{

}

void Level::loadLevelAssets(SDL_Renderer * renderer)
{
    mRenderer = renderer;
    mFont = TTF_OpenFont(GAME_FONT_MISSION_FILE, 16);
    
    if(mFont == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Level font unloaded %s", SDL_GetError());
        return;
    }
    
    mIntroSurface = SDL_LoadPNG(GAME_IMAGES_START_LEVEL);
    
    if(mIntroSurface == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Surface level Intro Failed %s", SDL_GetError());
        return;
    }
    
    mIntroTexture = SDL_CreateTextureFromSurface(mRenderer, mIntroSurface);
    
    if(mIntroTexture == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Texture level Intro Failed %s", SDL_GetError());
        return;
    }
    
    std::ifstream fichier(GAME_RESSOURCE_JSON_LEVELS);
    if (!fichier.is_open()) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to open %s", GAME_RESSOURCE_JSON_LEVELS);
        return;
    }    
    
    try {
    
        mContentLevels = nlohmann::json::parse(fichier);
        
    } catch (const nlohmann::json::exception& e) {
        
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to access levels.json %s", e.what());
        
        return;
        
    }
    int level = 0;
    
    for(const auto &lvl : mContentLevels.at("levels"))
    {
        mlevelsDetails[level].presentation = lvl.at("presentation_txt").get<std::string>();
        mlevelsDetails[level].enemies = lvl.at("objectif_ennemis").get<int>();
        mlevelsDetails[level].meteors = lvl.at("objectif_meteors").get<int>();
        mlevelsDetails[level].waves_time = lvl.at("timer_waves").get<int>();
        mlevelsDetails[level].gain = lvl.at("recompense").get<int>();
        mlevelsDetails[level].lifes = lvl.at("nb_bonus").get<int>();
        level++;
    }
    
    SDL_Color color = {255,255,255, SDL_ALPHA_OPAQUE};
    
    mPresentationSurface = TTF_RenderText_Blended_Wrapped(mFont, mlevelsDetails[mlevel].presentation.c_str(), 0, color, (GAME_WINDOW_WIDTH/3)*2);
    mPresentationTexture = SDL_CreateTextureFromSurface(mRenderer, mPresentationSurface);
    
}

void Level::playLevel()
{

}
void Level::showEndGameScreen()
{

}
void Level::updateMissionScreen(float dt)
{

}
void Level::renderMissionScreen()
{

    SDL_FRect dest = {0,0, GAME_WINDOW_WIDTH, GAME_WINDOW_HEIGHT};
    SDL_RenderTexture(mRenderer, mIntroTexture, NULL, &dest);
    
    dest = {10, 10, (GAME_WINDOW_WIDTH/3)*2, GAME_WINDOW_HEIGHT-20};
    
    
    SDL_SetRenderDrawColor(mRenderer, 0,0,0, 128);
    if(!SDL_RenderFillRect(mRenderer, &dest))
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to Draw background mission rect %s", SDL_GetError());
        
        return;
    }
    
    dest = {20, 20, (GAME_WINDOW_WIDTH/3)*2-20, GAME_WINDOW_HEIGHT-40};
    SDL_RenderTexture(mRenderer, mPresentationTexture, NULL, &dest);

}
void Level::updatePlayLevel(float dt)
{

}
void Level::renderPlayLevel()
{

}
void Level::updateEndScreen(float dt)
{

}
void Level::renderEndscreen()
{

}
Level::~Level()
{
    SDL_DestroySurface(mIntroSurface);
    SDL_DestroyTexture(mIntroTexture);
    SDL_DestroySurface(mPresentationSurface);
    SDL_DestroyTexture(mPresentationTexture);
}