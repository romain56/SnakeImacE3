#include <iostream>
#include <vector>
#include <random>
#include <optional>
#include <terminal_ctrl.hpp>
#include <chrono>
#include <thread>
#include <raylib.h>

enum Dir{
    RIGHT,LEFT,BOT,TOP
};

struct vec2{
    float x;
    float y;
};

bool isCollide( vec2 c1, vec2 c2){
    return int(c1.x) == int(c2.x) && int(c1.y) == int(c2.y);
}

bool isCollideList( vec2 c, std :: vector< vec2 > ListBlock){
    for( vec2 b : ListBlock ){
        if (isCollide(c,b)){
            return true;
        }
    }
    return false;
}

bool isIndoor( vec2 c , int nbRectW , int nbRectH){
    return c.x < nbRectW - 1 && c.x > 0 && c.y < nbRectH - 1 && c.y > 0;
}

void draw(vec2 p , int RectW, int RectH, Color color){
    DrawRectangle( RectW * int(p.x) ,  RectH * int(p.y) , RectW, RectH, color);
}

void drawList( std :: vector< vec2 > ListP , int RectW , int RectH , Color color){
    for( vec2 p : ListP ){
        DrawRectangle( RectW * int(p.x) ,  RectH * int(p.y) , RectW, RectH, color);
    }
}

void drawLvl( std :: vector< std :: vector<int> > lvl , int RectW , int RectH){
    for (std::size_t i = 0; i < lvl.size(); ++i){
        for (std::size_t j = 0; j < lvl[i].size(); ++j){
            if (lvl[i][j] == 0){
                DrawRectangle( RectW * i ,  RectH * j , RectW, RectH, GRAY);
            }
            else if (lvl[i][j] == 1){
                DrawRectangle( RectW * i ,  RectH * j , RectW, RectH, WHITE);
            }
        }
    }
}

int main()
{

    vec2 snake {1.0f,2.0f};
    std :: vector< vec2 > snakeBody {};
    
    vec2 currentApple {1.0f,5.0f};
    std::cout<< " coordonnées pomme x:"<< currentApple.x << " coordonnées pomme y :"<< currentApple.y <<std ::endl;
    Dir curentDir = BOT;

    std :: vector<Dir> AllDirections {BOT,TOP,RIGHT,LEFT};

     //creation de la fenetre du jeu
    int width {600};
    int height {600};
    InitWindow(width, height, "Snake");

    std :: cout<< "Bienvenue dans le jeu du Snake"<<std ::endl;
    std :: cout<< "Choisissez la taille du plateau :"<<std ::endl;
    std :: cout<< "1. Petit (15x15)"<<std ::endl;
    std :: cout<< "2. Moyen (20x20)"<<std ::endl;
    std :: cout<< "3. Grand (30x20)"<<std ::endl;
    
    std ::size_t choice;
    std::cin >> choice;
    
    int nbRectW { 0 };
    int nbRectH { 0 };
    if (choice == 1){
        std::cout<< "Vous avez choisi le plateau de taille 15x15"<<std::endl;
        nbRectW = 15 ;
        nbRectH = 15 ;
    }
    else if (choice == 2){
        std::cout<< "Vous avez choisi le plateau de taille 20x20"<<std::endl;
        nbRectW = 20 ;
        nbRectH = 20 ;
    }
    else if (choice == 3){
        std::cout<< "Vous avez choisi le plateau de taille 30x20"<<std::endl;
        nbRectW = 30 ;
        nbRectH = 20 ;
    }
    else{
        std::cout<< "Choix invalide, le jeu va se fermer."<<std::endl;
        return 0;
    }

    int RectW {width / nbRectW}; 
    int RectH {height / nbRectH};


    std :: vector<std:: vector< vec2 >> all_walls;
    
    std :: vector<std::vector<int>> font ;
    all_walls.push_back({});
    for (int i = 0; i < nbRectH; ++i){
        std::vector<int> row;
        for (int j = 0; j < nbRectW; ++j){
            if (i == 0 || i == nbRectH - 1 || j == 0 || j == nbRectW - 1){
                row.push_back(0); // mur
            }
            else{
                row.push_back(1); // espace vide
            }
        }
        font.push_back(row);
    }

    all_walls.push_back({});
    std :: vector<std::vector<int>> lvl2 {font};
     for (float i = 0; i < nbRectH; ++i){
        for (float j = 0; j < nbRectW; ++j){
            if (i == 5 && j > nbRectW/2 && j < nbRectW/2 +6){
                all_walls[1].push_back({i, j}); // ajout du mur à la liste des murs.
            }
        }
    }

    int score {0};
    int currentLvl {0};
    float speed {0.1f};
    
    bool running {true};
    SetTargetFPS(10);
    
    //boucle de jeu
    while( !WindowShouldClose() && running && isIndoor(snake , nbRectW, nbRectH ) ){
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        drawLvl(font, RectW, RectH);
        draw(currentApple, RectW, RectH, RED);

        vec2 previousSnake = snake;
        
        if (IsKeyPressed(KEY_LEFT) && curentDir != RIGHT)
            curentDir = LEFT;
        else if (IsKeyPressed(KEY_RIGHT) && curentDir != LEFT)
            curentDir = RIGHT;
        else if (IsKeyPressed(KEY_UP) && curentDir != BOT)
            curentDir = TOP;
        else if (IsKeyPressed(KEY_DOWN) && curentDir != TOP)
            curentDir = BOT;
            
        if (curentDir == BOT)
            snake.y += speed;
        else if (curentDir == TOP)
            snake.y -= speed;
        else if (curentDir == RIGHT)
            snake.x += speed;
        else if (curentDir == LEFT)
            snake.x -= speed;

        std::cout<< " coordonnées previous x :"<< previousSnake.x << " coordonnées previous y :"<< previousSnake.y <<std ::endl;
        
        if (!snakeBody.empty() && abs(previousSnake.x - int(previousSnake.x)) < 0.1f && abs(previousSnake.y - int(previousSnake.y)) < 0.1f){
            for (std::size_t i = snakeBody.size(); i > 1; --i){
                snakeBody[i - 1] = snakeBody[i - 2];
            }
            if (curentDir == BOT) {
                snakeBody[0] = {previousSnake.x, previousSnake.y-1};
            } 
            else if (curentDir == TOP) {
                snakeBody[0] = {previousSnake.x, previousSnake.y+1};
            }
            else if (curentDir == RIGHT) {
                snakeBody[0] = {previousSnake.x+1, previousSnake.y};
            }   
            else {
                snakeBody[0] = {previousSnake.x-1, previousSnake.y};
            }
            std::cout<< " coordonnées body x :"<< int(snakeBody[0].x) << " coordonnées body y :"<< int(snakeBody[0].y)<<std ::endl;
        } 


        draw(snake, RectW, RectH, GREEN);
        drawList(snakeBody, RectW, RectH, GREEN);

        if (isCollide( snake , currentApple )){
            
            score++;
            std::cout<< "collision avec la pomme"<<std::endl;
            
            currentApple.x = rand() % (nbRectW - 6) + 3;
            currentApple.y = rand() % (nbRectH - 6) + 3;
            while(isCollideList(currentApple, snakeBody) || isCollide(currentApple, snake) || isCollideList(currentApple, all_walls[currentLvl])){
                currentApple.x = rand() % (nbRectW - 6) + 3;
                currentApple.y = rand() % (nbRectH - 6) + 3;
            }
            std::cout<< " coordonnées pomme x:"<< currentApple.x << " coordonnées pomme y :"<< currentApple.y <<std ::endl;
            

            if (score % 2 == 0 && currentLvl < all_walls.size() - 1) {
                currentLvl++;
                std::cout << "Niveau suivant ! Niveau actuel : " << currentLvl + 1 << std::endl;
                snakeBody = {};
                snake = {1.0f, 5.0f}; // reset de la snake position
                draw(snake, RectW, RectH, GREEN);
                drawList(all_walls[currentLvl], RectW, RectH, GRAY);
                draw(currentApple, RectW, RectH, RED);
                std::this_thread::sleep_for(std::chrono::milliseconds(1500));  
            }
            else {
                snakeBody.push_back(previousSnake);
            }
        }

        for (vec2 wall : all_walls[currentLvl]){
            if (isCollide(snake, wall)){
                std::cout<< "collision avec le mur"<<std::endl;
                draw(snake, RectW, RectH, GRAY);
                std::this_thread::sleep_for(std::chrono::milliseconds(1500)); 
                running = false;
            }
        }
        drawList(all_walls[currentLvl], RectW, RectH, BLACK);
        
        for (vec2 b : snakeBody){
            if (isCollide(snake,b)){
                std::cout<< "collision avec le corps"<<std::endl;
                std::cout<< "coordonnées du corps x :"<< b.x << " coordonnées du corps y :"<< b.y <<std ::endl;
                draw(snake, RectW, RectH, GRAY);
                std::this_thread::sleep_for(std::chrono::milliseconds(10000));
                running = false;
            }
        }

       
       
        std::cout<< " coordonnées x :"<< snake.x << " coordonnées y :"<< snake.y <<std ::endl;
        
        //simule un tour avec une pause
        EndDrawing();
    }

    //fermeture de la fenetre du jeu
    CloseWindow();
}