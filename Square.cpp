#include "Square.h"

Square::Square(int n, int posi){

    number = n;
    tempNumber = n;
    x = posi % 4;
    y = posi / 4;
    rect = {((x)*90) + 140, ((y)*90) + 210, 70, 70};
}

void Square::dislay(SDL_Renderer *renderer, TTF_Font *font){


    foundColor(number, renderer);
    SDL_RenderFillRect(renderer, &rect);

    numberString = std::to_string(number);
    if(number <= 4){//on choisit la bonne couleur
        numberStringSurface = TTF_RenderText_Blended(font, numberString.c_str(), {119,110,101,SDL_ALPHA_OPAQUE}); 
    }
    else{
        numberStringSurface = TTF_RenderText_Blended(font, numberString.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    }
    numberStringTexture = SDL_CreateTextureFromSurface(renderer, numberStringSurface);
    int iW, iH;
    SDL_QueryTexture(numberStringTexture, NULL, NULL, &iW, &iH);
    numberStringRect = {(rect.x+(rect.w)/2)-iW/2, (rect.y+(rect.h)/2)-iH/2, iW, iH}; 
    SDL_RenderCopy(renderer, numberStringTexture, NULL, &numberStringRect);
}

void Square::animeMove(int direction){
    switch (direction)
    {
    case 0:
        rect.x += velocity;
        break;
    case 2:
        rect.x -= velocity;
        break;
    case 1:
        rect.y -= velocity;
        break;
    case 3:
        rect.y += velocity;
        break;
    }
}

void Square::animationApparution(int i){ //la taille des carrés est de 100 et la velocity d'agrandissement de 20 donc on va faire 5 fois i
    rect.x = ((x)*90) + 140 + 35 -i*5; 
    rect.y = ((y)*90) + 210 + 35 -i*5;
    rect.w = i*10;
    rect.h = i*10;
}

void Square::foundColor(int colorNumber, SDL_Renderer *renderer){
    switch (colorNumber)
    {
    case 0:
        SDL_SetRenderDrawColor(renderer,  204, 192, 179, SDL_ALPHA_OPAQUE);
        break;
    case 2:
        SDL_SetRenderDrawColor(renderer,  238, 228, 218, SDL_ALPHA_OPAQUE);
        break;
    case 4:
        SDL_SetRenderDrawColor(renderer,  237, 224, 200, SDL_ALPHA_OPAQUE);
        break;
    case 8:
        SDL_SetRenderDrawColor(renderer,  242, 177, 121, SDL_ALPHA_OPAQUE);
        break;
    case 16:
        SDL_SetRenderDrawColor(renderer,  245, 149, 99, SDL_ALPHA_OPAQUE);
        break;
    case 32:
        SDL_SetRenderDrawColor(renderer,  246, 124, 95, SDL_ALPHA_OPAQUE);
        break;
    case 64:
        SDL_SetRenderDrawColor(renderer,  246, 94, 59, SDL_ALPHA_OPAQUE);
        break;

    case 128:
        SDL_SetRenderDrawColor(renderer,  241, 208, 118, SDL_ALPHA_OPAQUE);
        break;
    case 256:
        SDL_SetRenderDrawColor(renderer,  241, 205, 101, SDL_ALPHA_OPAQUE);
        break;
    case 512:
        SDL_SetRenderDrawColor(renderer,  241, 202, 83, SDL_ALPHA_OPAQUE);
        break;
    case 1024:
        SDL_SetRenderDrawColor(renderer,  240, 197, 66, SDL_ALPHA_OPAQUE);
        break;
    case 2048:
        SDL_SetRenderDrawColor(renderer,  240, 194, 48, SDL_ALPHA_OPAQUE);
        break;
    default:
        SDL_SetRenderDrawColor(renderer,  51, 63, 62, SDL_ALPHA_OPAQUE);
        break;
    }
}

Square::~Square(){
    SDL_DestroyTexture(numberStringTexture);
    SDL_FreeSurface(numberStringSurface);
}

