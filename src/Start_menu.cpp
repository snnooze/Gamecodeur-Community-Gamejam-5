#include "Start_menu.hpp"

Start_menu::Start_menu()
{

}

void Start_menu::addMessage(SDL_Renderer * renderer, std::string &message, TTF_Font  * font)
{
    mRenderer = renderer;
    mFont = font;
    SDL_Color blanc {255, 255, 255, SDL_ALPHA_OPAQUE};
    mSurface = TTF_RenderText_Blended(mFont, message.c_str(), 0, blanc);
    if(mSurface == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Start Menu Surface Failed : %s" , SDL_GetError() );
    }
    
    mTexture = SDL_CreateTextureFromSurface(mRenderer, mSurface );
    
    if(mTexture == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Start Menu Texture Failed : %s" , SDL_GetError() );
    }

}

void Start_menu::update(float &dt, SDL_FRect pos)
{
    mPosA = pos;   
}

void Start_menu::render()
{
    if(!SDL_RenderTexture(mRenderer, mTexture, NULL, &mPosA))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Start Menu Failed to render : %s" , SDL_GetError() );
    }
}

Start_menu::~Start_menu()
{
    SDL_DestroySurface(mSurface);
    SDL_DestroyTexture(mTexture);

}