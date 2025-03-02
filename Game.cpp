#include "Game.h"

void Game:: initialiseGame(){

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    
    window = SDL_CreateWindow("2048", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    icon = IMG_Load("Graphics/icon.png");
    scoresTexture = IMG_LoadTexture(renderer,"Graphics/scores.png");
    bestTexture = IMG_LoadTexture(renderer,"Graphics/best.png");
    paragraphTexture = IMG_LoadTexture(renderer,"Graphics/paragraph.png");
    numberTexture = IMG_LoadTexture(renderer,"Graphics/2048+.png");
    SDL_SetWindowIcon(window,icon);

    TTF_Init();
    font = TTF_OpenFont("Font/OdisseiaTest-Black.otf", 40);  
    font2 = TTF_OpenFont("Font/OdisseiaTest-Black.otf", 35); 
    scorefont = TTF_OpenFont("Font/OdisseiaTest-Black.otf", 35);  
    carre.push_back(Square(2,0));
    carre.push_back(Square(4,5));

    meilleurscore = readBestScore();
}

void Game::animation(char direction){
    switch (direction){
        case 'R':
            for(int i = 0; i < 9; i++){
                for(int j = 0; j < carre.size(); j++){
                    carre[j].animeMove(0);
                }
                drawGame();
                SDL_Delay(10);
            }
            //on reset le velocity
            for(int j = 0; j < carre.size(); j++){
                carre[j].velocity = 0;
            }
        break;
        case 'L':
            for(int i = 0; i < 9; i++){
                for(int j = 0; j < carre.size(); j++){
                    carre[j].animeMove(2);
                }
                drawGame();
                SDL_Delay(10);
            }
            for(int j = 0; j < carre.size(); j++){
                carre[j].velocity = 0;
            }
            break;
        case 'D':
            for(int i = 0; i < 9; i++){
                for(int j = 0; j < carre.size(); j++){
                    carre[j].animeMove(3);
                }
                drawGame();
                SDL_Delay(10);
            }
            for(int j = 0; j < carre.size(); j++){
                carre[j].velocity = 0;
            }
        break;
        case 'U':
            for(int i = 0; i < 9; i++){
                for(int j = 0; j < carre.size(); j++){
                    carre[j].animeMove(1);
                }
                drawGame();
                SDL_Delay(10);
            }
            for(int j = 0; j < carre.size(); j++){
                carre[j].velocity = 0;
            }
        break;
    } 
    update();
    drawGame();
    SDL_Delay(10);
    gameover();
}

int Game:: generate2or4(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    double randomValue = dis(gen);
    return (randomValue< 0.9) ? 2:4;
}

int Game::generateRandomNumber(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 0.15);

    double randomValue = dis(gen);
    return randomValue * 100;
}


void Game::animation2(){//on appellera toujours cette fonction pour les deux derniers éléments de la liste
    int aleatoire = 0;
    int count = 0;
    bool test = true;
    
    do{
        aleatoire = generateRandomNumber();
        if(getSquare(aleatoire % 4, aleatoire / 4) == 0){
            test = false;
        }
        else{
            count++;
            if(count == 16){                
                break;
                running =  false;
            }
        }
    }while(test);
    
    carre.push_back(Square(generate2or4(), aleatoire));
    for(int i = 1; i < 8; i++){
        carre.back().animationApparution(i);
        drawGame();
        SDL_Delay(10);
    }
}

void Game:: drawGame(){
    
    SDL_SetRenderDrawColor(renderer,  250, 248, 239, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer,  187, 173, 160, SDL_ALPHA_OPAQUE);//le rectangle de bas du jeu
    SDL_RenderFillRect(renderer, &backgroundSquareRect);//le rectangle de bas du jeu
    for(int i = 0; i< 4; i++){
        for(int j = 0; j < 4; j++){
            rect = {(i*90) + 140, (j*90) + 210, 70, 70};
            SDL_SetRenderDrawColor(renderer,  204, 192, 179, SDL_ALPHA_OPAQUE);
            SDL_RenderFillRect(renderer, &rect);

        }
    }
    for(int i = 0; i < carre.size(); i++){
        std::string a = std::to_string(carre[i].number);
        if(a.size() < 3){
            carre[i].dislay(renderer, font);
        }
        else{
            carre[i].dislay(renderer, font2);
        }
        
    }

    SDL_RenderCopy(renderer, scoresTexture, NULL, &scoresRect);
    SDL_RenderCopy(renderer, bestTexture, NULL, &bestRect);
    SDL_RenderCopy(renderer, paragraphTexture, NULL, &paragraphRect);
    SDL_RenderCopy(renderer, numberTexture, NULL, &numberRect);

    std::string a = std::to_string(score);
    scoreSurface = TTF_RenderText_Blended(scorefont, a.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
    SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {388 - iW/2, 90, scoreSurface->w, scoreSurface->h};
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    a = std::to_string(meilleurscore);
    meilleurscoreSurface = TTF_RenderText_Blended(scorefont, a.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
    meilleurscoreTexture = SDL_CreateTextureFromSurface(renderer, meilleurscoreSurface);
    SDL_QueryTexture(meilleurscoreTexture, NULL, NULL, &iW, &iH);
    scoreRect = {532 - iW/2, 90, meilleurscoreSurface->w, meilleurscoreSurface->h};
    SDL_RenderCopy(renderer, meilleurscoreTexture, NULL, &scoreRect);

    SDL_RenderPresent(renderer);

}

void Game:: runGame(){
    while(running){
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_KEYDOWN:
                    switch(event.key.keysym.sym){
                        case SDLK_UP:
                            move(1);//pour le haut
                            animation('U');
                            animation2();
                            break;
                        case SDLK_DOWN:
                            move(3);//pour le bas
                            animation('D');
                            animation2();
                            break;
                        case SDLK_RIGHT:
                            move(0); //o pour la droite
                            animation('R');
                            animation2();
                            break;
                        case SDLK_LEFT:
                            move(2); // 2 pour la gauche
                            animation('L');
                            animation2();
                            break;
                    }
                break;
                case SDL_QUIT:
                    running = false;
                    break;
            }
        }
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            afterGraphicTimer = actuelTimer;
            drawGame();
            gameover();
            YouWin();
        } 
    }
    stockBestScore();
}

void Game:: exitGame(){
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_DestroyTexture(scoreTexture);
    SDL_DestroyTexture(paragraphTexture);
    SDL_DestroyTexture(scoresTexture);
    SDL_DestroyTexture(bestTexture);
    SDL_DestroyTexture(numberTexture);
    SDL_FreeSurface(scoreSurface);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();
}

int Game::getSquare(int x, int y){
    int number = 0;
    for(int i = 0; i < carre.size(); i++){
        if(carre[i].x == x && carre[i].y == y){
            number = carre[i].tempNumber;  
        }
    }
    return number;
}

void Game::move(int direction){

        switch (direction){
        case 0://0 pour la droite
            
            for(int k = 3; k >= 0; k--){//on commence à parcourir de la droite vers la gauche
                for(int i = 0; i < carre.size(); i++){//on parcout tous les elements de la grille
                    if(carre[i].x == k){
                        for(int j = carre[i].x + 1; j <=3; j++){
                            if(getSquare(j, carre[i].y) == 0){
                                carre[i].x++;
                                carre[i].velocity += 10;
                            }
                            else{
                                if(getSquare(j, carre[i].y) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].y]){
                                        carre[i].tempNumber *= 2;
                                        carre[i].x++;
                                        carre[i].velocity += 10;
                                        sommesIsDone[carre[i].y] = true;
                                        score += carre[i].tempNumber;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            break;
        case 2://2 pour la gauche
            
            for(int k = 0; k <= 3; k++){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].x == k){
                        for(int j = carre[i].x - 1; j >= 0; j--){
                            if(getSquare(j, carre[i].y) == 0 ){
                                carre[i].x--;
                                carre[i].velocity += 10;
                            }
                            else{
                                if(getSquare(j, carre[i].y) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].y]){
                                        carre[i].tempNumber *= 2;
                                        carre[i].x--;
                                        carre[i].velocity += 10;
                                        sommesIsDone[carre[i].y] = true;
                                        score += carre[i].tempNumber;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            break;
       case 1://1 pour le haut
            
            for(int k = 0; k <= 3; k++){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].y == k){
                        for(int j = carre[i].y - 1; j >= 0; j--){
                            if(getSquare(carre[i].x, j) == 0){
                                carre[i].y--;
                                carre[i].velocity += 10;
                            }
                            else{
                                if(getSquare(carre[i].x, j) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].x]){
                                        carre[i].tempNumber *= 2;
                                        carre[i].y--;
                                        carre[i].velocity += 10;
                                        sommesIsDone[carre[i].x] = true;
                                        score += carre[i].tempNumber;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            break;
        case 3://3 pour le bas
            for(int k = 3; k >= 0; k--){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].y == k){
                        for(int j = carre[i].y + 1; j <=3; j++){
                            if(getSquare(carre[i].x, j) == 0){
                                carre[i].y++;
                                carre[i].velocity += 10;
                            }
                            else{
                                if(getSquare(carre[i].x, j) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].x]){
                                        carre[i].tempNumber *= 2;
                                        carre[i].y++;
                                        carre[i].velocity += 10;
                                        sommesIsDone[carre[i].x] = true;
                                        score += carre[i].tempNumber;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            break;
       }
   
}

void Game:: update(){

    std::vector <Square> carre2;

    for(int i = 0; i < carre.size(); i++){
        for(int j = 0; j < carre.size(); j++){
            if(i != j){
                if(carre[i].x == carre[j].x && carre[i].y == carre[j].y){
                    if(carre[i].tempNumber < carre[j].tempNumber){
                        carre[i].tempNumber = 0;
                    }
                    else{
                        carre[j].tempNumber = 0;
                    }
                }
            }
        }
    }

    for(int i = 0; i < carre.size(); i++){//copie sans les doublons
        if(carre[i].tempNumber != 0){
            carre2.push_back(Square(carre[i].tempNumber, carre[i].x + 4 * carre[i].y));
        }
    }
    carre.clear();
    for(int i = 0; i < carre2.size(); i++){//
        carre.push_back(Square(carre2[i].tempNumber, carre2[i].x + 4 * carre2[i].y));

    }  
}

void Game::gameover(){
    bool end = false;
    if(carre.size() == 16){//on verifie qu'on a 16 element
        //il faut verifier qu'aucun mouvement n'est encore possible
        for(int k = 3; k >= 0; k--){//on commence à parcourir de la droite vers la gauche
                for(int i = 0; i < carre.size(); i++){//on parcout tous les elements de la grille
                    if(carre[i].x == k){
                        for(int j = carre[i].x + 1; j <=3; j++){
                            if(getSquare(j, carre[i].y) == 0){
                                end = true;
                            }
                            else{
                                if(getSquare(j, carre[i].y) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].y]){
                                        end = true;
                                        sommesIsDone[carre[i].y] = true;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
         for(int k = 0; k <= 3; k++){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].x == k){
                        for(int j = carre[i].x - 1; j >= 0; j--){
                            if(getSquare(j, carre[i].y) == 0 ){
                                end = true;
                            }
                            else{
                                if(getSquare(j, carre[i].y) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].y]){
                                        end = true;
                                        sommesIsDone[carre[i].y] = true;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            for(int k = 0; k <= 3; k++){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].y == k){
                        for(int j = carre[i].y - 1; j >= 0; j--){
                            if(getSquare(carre[i].x, j) == 0){
                                end = true;
                            }
                            else{
                                if(getSquare(carre[i].x, j) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].x]){
                                        end = true;
                                        sommesIsDone[carre[i].x] = true;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            for(int k = 3; k >= 0; k--){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].y == k){
                        for(int j = carre[i].y + 1; j <=3; j++){
                            if(getSquare(carre[i].x, j) == 0){
                                end = true;
                            }
                            else{
                                if(getSquare(carre[i].x, j) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].x]){
                                        end = true;
                                        sommesIsDone[carre[i].x] = true;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            for(int k = 3; k >= 0; k--){
                for(int i = 0; i < carre.size(); i++){
                    if(carre[i].y == k){
                        for(int j = carre[i].y + 1; j <=3; j++){
                            if(getSquare(carre[i].x, j) == 0){
                                end = true;
                            }
                            else{
                                if(getSquare(carre[i].x, j) == carre[i].tempNumber){
                                    if(!sommesIsDone[carre[i].x]){
                                        end = true;
                                        sommesIsDone[carre[i].x] = true;
                                    }
                                }
                                else{
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            for(int i = 0; i < 4; i++){
                sommesIsDone[i] = false;
            }
            if(!end){
                running = false;
                std::string a = "Game Over";
                scoreSurface = TTF_RenderText_Blended(scorefont, a.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
                scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
                SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
                scoreRect = {310 - iW/2, 380-iH/2, scoreSurface->w, scoreSurface->h};
                SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);
                SDL_RenderPresent(renderer);
                SDL_Delay(2000);
            }  
    }
        
}

void Game::stockBestScore(){
    
    if(score > meilleurscore)
    {
        std::ofstream fichier("bestscore.txt",std::ios::trunc );
        if(fichier.is_open()){
            fichier << score; 
            fichier.close();    
        }
        else{
            std::cout<<"Impossible d'ouvrir le fichier\n";
        }
    }
}

int Game::readBestScore(){
    std::ifstream fichier("bestscore.txt");
    int actuelBestScore = 0;
    if(fichier.is_open()){
        fichier >> actuelBestScore;
        fichier.close();
    }
    else{
        std::cout<<"Impossible d'ouvrir le fichier\n";
    }
    return actuelBestScore;
}

void Game::YouWin(){
    for(int i = 0; i < carre.size(); i++){
        if(getSquare(carre[i].x, carre[i].y) == 2048){
            running = false;
            std::string a = "You Win";
            scoreSurface = TTF_RenderText_Blended(scorefont, a.c_str(), {255,255,255,SDL_ALPHA_OPAQUE});
            scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);
            SDL_QueryTexture(scoreTexture, NULL, NULL, &iW, &iH);
            scoreRect = {310 - iW/2, 380-iH/2, scoreSurface->w, scoreSurface->h};
            SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);
            SDL_RenderPresent(renderer);
            SDL_Delay(2000);
        }
    }
}