#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <string>
#include <iostream>
#include <vector>
#include "Square.h"
#include <random>
#include <fstream>

class Game{

    public:
        void initialiseGame();
        void runGame();
        void exitGame();
        void drawGame();
        void animation(char direction);
        void animation2();
        void update();
        void move(int direction);
        int generate2or4();
        int generateRandomNumber();
        int getSquare(int x, int y);
        void gameover();
        void stockBestScore();
        int readBestScore();
        void YouWin();
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int WIDTH = 620 , HEIGHT= 620;
        int  actuelTimer =0, afterGraphicTimer = 0, fps = 1000;
        bool running = true;
        SDL_Surface *icon = nullptr;
        SDL_Event event;
        TTF_Font *font;
        TTF_Font *font2;
        TTF_Font *scorefont;

        int iW, iH;
        SDL_Rect rect = {0, 0, 100, 100}; //pour les square de base avec les marges
        SDL_Rect backgroundSquareRect = {120, 190, 380, 380};
        int nombreAleatoire = 0;  
        int score = 0;
        std::string scoreText = "Score :";
        SDL_Rect scoreRect;
        SDL_Texture *scoreTexture = nullptr;
        SDL_Surface *scoreSurface = nullptr;

        int meilleurscore = 0;
        SDL_Texture *meilleurscoreTexture = nullptr;
        SDL_Surface *meilleurscoreSurface = nullptr;

        std::vector <Square> carre;
        bool sommesIsDone[4] = {false, false, false, false};

        SDL_Rect scoresRect = {324, 50 , 128, 74};
        SDL_Rect bestRect = {468, 50, 128, 74};
        SDL_Rect paragraphRect = {30, 140, 560, 40};
        SDL_Rect numberRect = {0, 40, 300, 88};

        SDL_Texture *scoresTexture = nullptr;
        SDL_Texture *bestTexture = nullptr;
        SDL_Texture *paragraphTexture = nullptr;
        SDL_Texture *numberTexture = nullptr;
};
