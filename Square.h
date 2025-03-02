#include <SDL.h>
#include <SDL_ttf.h>
#include <string.h>
#include <iostream>
#include <vector>

class Square{
    public:
        Square(int n, int posi);
        ~Square();
        void dislay(SDL_Renderer *renderer, TTF_Font *font);
        void foundColor(int colorNumber, SDL_Renderer *renderer);
        void animeMove(int direction);
        void animationApparution(int i);
        int x = 0, y = 0;
        int number, tempNumber;
        SDL_Rect rect;
        int velocity = 0;
    private:
        std::string numberString ="";
        SDL_Rect numberStringRect;
        SDL_Surface *numberStringSurface = nullptr;
        SDL_Texture *numberStringTexture = nullptr;
        int squaresize = 90, margin = 20, x_margin = 120 , y_margin = 190;
        //Les principaux attributs
        
};
