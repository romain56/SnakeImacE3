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
    int x;
    int y;
};

class Board{
    int width;
    int height;
    std::vector<std::vector<vec2>> allWalls;
    std::vector<std::vector<std::vector<int>>> allLvl;
    std::size_t currentLvl;

public:
    Board(int width, int height, int choice)
        : width(width),
          height(height)
    {
        currentLvl = choice;
        allWalls.push_back({});
        allWalls.push_back({});
        allWalls.push_back({});
        allLvl.push_back({});
        allLvl.push_back({});
        allLvl.push_back({});

        for (int y = 0; y < height; ++y){
            std::vector<int> firstRow;
            std::vector<int> secondRow;
            std::vector<int> thirdRow;
            for (int x = 0; x < width; ++x){
                if (x == 0 || x == width - 1 || y == 0 || y == height - 1){
                    allWalls[0].push_back({x, y});
                    allWalls[1].push_back({x, y});
                    allWalls[2].push_back({x, y});
                    firstRow.push_back(0);
                    secondRow.push_back(0);
                    thirdRow.push_back(0);
                }
                else if (x % 3 == 0 && y % 3 == 0){
                    allWalls[1].push_back({x, y});
                    allWalls[2].push_back({x, y});
                    firstRow.push_back(1);
                    secondRow.push_back(0);
                    thirdRow.push_back(0);
                }

                else if (x % 3 == 2 && y % 3 == 2){
                    allWalls[2].push_back({x, y});
                    firstRow.push_back(1);
                    secondRow.push_back(1);
                    thirdRow.push_back(0);
                }

                else if (x % 3 == 2 && y % 3 == 0){
                    allWalls[2].push_back({x, y});
                    firstRow.push_back(1);
                    secondRow.push_back(1);
                    thirdRow.push_back(0);
                }

                else if (x % 3 == 0 && y % 3 == 2){
                    allWalls[2].push_back({x, y});
                    firstRow.push_back(1);
                    secondRow.push_back(1);
                    thirdRow.push_back(0);
                }

                else{
                    firstRow.push_back(1);
                    secondRow.push_back(1);
                    thirdRow.push_back(1);
                }
            }
            allLvl[0].push_back(firstRow);
            allLvl[1].push_back(secondRow);
            allLvl[2].push_back(secondRow);
        }
    }

    int getWidth() { return width; }
    int getHeight() { return height; }
    std::size_t getCurrentLevelNumber() { return currentLvl + 1; }
    std::size_t getLevelCount() { return allLvl.size(); }
    bool hasNextLevel() { return currentLvl + 1 < allLvl.size(); }
    void setCurrentLevelNumber(int i) { currentLvl = i; }

    const std::vector<vec2>& getCurrentWalls() {
        return allWalls[currentLvl];
    }

    const std::vector<std::vector<int>>& getCurrentLevel() const {
        return allLvl[currentLvl];
    }

    bool advanceLevel(){
        if (!hasNextLevel()){
            return false;
        }
        currentLvl++;
        return true;
    }

    bool isWall(vec2 position){
        if (position.x < 0 || position.x >= width ||
            position.y < 0 || position.y >= height){
            return true;
        }
        for (vec2 wall : allWalls[currentLvl]){
            if (position.x == wall.x && position.y == wall.y){
                return true;
            }
        }
        return false;
    }
};

class Snake{
    vec2 head{1, 2};
    Dir direction{BOT};
    std::vector<vec2> body;
    int score{0};

public:
    vec2 getHead() { return head; }
    Dir getDirection() { return direction; }
    const std::vector<vec2>& getBody() { return body; }
    int getScore() { return score; }

    void setDirection(Dir newDirection){
        direction = newDirection;
    }

    void move(){
        if (direction == BOT){
            head.y++;
        }
        else if (direction == TOP){
            head.y--;
        }
        else if (direction == RIGHT){
            head.x++;
        }
        else if (direction == LEFT){
            head.x--;
        }
    }

    void advanceBody(vec2 previousHead){
        for (std::size_t i = body.size(); i > 1; --i){
            body[i - 1] = body[i - 2];
        }
        if (!body.empty()){
            body[0] = previousHead;
        }
    }

    void grow(vec2 segment){
        body.push_back(segment);
    }

    void addScore(){
        ++score;
    }

    void reset(vec2 start = {1, 2}, Dir startDirection = BOT){
        head = start;
        body.clear();
        direction = startDirection;
    }
};

bool isCollide( vec2 c1, vec2 c2){
    return c1.x == c2.x && c1.y == c2.y;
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


bool existPath(vec2 c1, vec2 c2, Board& board){
    std::vector<std::vector<bool>> visited(
        board.getHeight(), std::vector<bool>(board.getWidth(), false)
    );
    for (int y = 0; y < board.getHeight(); ++y){
        for (int x = 0; x < board.getWidth(); ++x){
            visited[y][x] = board.isWall({x, y});
        }
    }

    std::vector<vec2> queue;
    queue.push_back(c1);
    while( queue.size()>0 ){
        vec2 head = queue[0];
        queue.erase(queue.begin());
        vec2 current = head;
        for(int i=-1; i<=1; i++ ){
            for(int j=-1; j<=1; j++ ){
                current.x = head.x + i;
                current.y = head.y + j;
                if (!board.isWall(current)){
                    if (!visited[current.y][current.x]){
                        visited[current.y][current.x] = true;
                        if ( isCollide( current, c2 )){
                            return true;
                        }
                        queue.push_back(current);
                        }
                    }
                }
            }
    }
    return false;
}
vec2 wallGenerator( int nbRectW, int nbRectH, vec2 snake, vec2 apple){
    return snake;
}

vec2 bfs(vec2 ghost, vec2 snake, Board& board){
    std::vector<std::vector<bool>> visited(
        board.getHeight(), std::vector<bool>(board.getWidth(), false)
    );
    for (int y = 0; y < board.getHeight(); ++y){
        for (int x = 0; x < board.getWidth(); ++x){
            visited[y][x] = board.isWall({x, y});
        }
    }
    std::vector<std::vector<vec2>> parent(
        board.getHeight(), std::vector<vec2>(board.getWidth(), {-1, -1})
    );
    std::vector<vec2> queue;
   
    queue.push_back(ghost);
    visited[ghost.y][ghost.x] = true;
    while( queue.size()>0 ){
        vec2 head = queue[0];
        queue.erase(queue.begin());
        vec2 current = head;
        for(int i=-1; i<=1; i++ ){
            for(int j=-1; j<=1; j++ ){
                current.x = head.x + i;
                current.y = head.y + j;
                if (!board.isWall(current)){
                    if (!visited[current.y][current.x]){
                        visited[current.y][current.x] = true;
                        parent[current.y][current.x] = head;
                        if ( isCollide( current, snake )){
                            while (!isCollide(parent[current.y][current.x], ghost))
                            {
                                current = parent[current.y][current.x];
                            }
                            
                            return current;
                        }
                        queue.push_back(current);
                        }
                    }
                }
            }
        }
    return ghost; // pas de chemin trouvé, retourne la position actuelle du fantôme  
}

vec2 spawnFood(int nbRectW, int nbRectH, std::vector<vec2> walls, vec2 snake,
               std::vector<vec2> snakeBody, std::vector<vec2> foods) {
    vec2 food;
    do {
        food.x = rand() % (nbRectW - 6) + 3;
        food.y = rand() % (nbRectH - 6) + 3;
    } while (isCollideList(food, snakeBody) || isCollide(food, snake) ||
             isCollideList(food, walls) || isCollideList(food, foods));
    return food;
}

void resetFoodList(std::vector<vec2>& foods, int foodCount, int nbRectW, int nbRectH,
                   std::vector<vec2> walls, vec2 snake, std::vector<vec2> snakeBody) {
    foods.clear();
    for (int i = 0; i < foodCount; ++i){
        foods.push_back(spawnFood(nbRectW, nbRectH, walls, snake, snakeBody, foods));
    }
}

int main()
{

    Snake snake;
    snake.reset();
    
     //creation de la fenetre du jeu
    int width {600};
    int height {600};
    InitWindow(width, height, "Snake");

    std :: cout<< "Bienvenue dans le jeu du Snake"<<std ::endl;
    std :: cout<< "Choisissez la taille du plateau :"<<std ::endl;
    std :: cout<< "1. Petit (15x15)"<<std ::endl;
    std :: cout<< "2. Moyen (20x20)"<<std ::endl;
    std :: cout<< "3. Grand (30x20)"<<std ::endl;
    
    int choice;
    std::cin >> choice;

    
    int nbRectW { 0 };
    int nbRectH { 0 };
    int foodCount { 0 };
    if (choice == 1){
        std::cout<< "Vous avez choisi le plateau de taille 15x15"<<std::endl;
        nbRectW = 15 ;
        nbRectH = 15 ;
        foodCount = 1;
    }
    else if (choice == 2){
        std::cout<< "Vous avez choisi le plateau de taille 20x20"<<std::endl;
        nbRectW = 20 ;
        nbRectH = 20 ;
        foodCount = 2;
    }
    else if (choice == 3){
        std::cout<< "Vous avez choisi le plateau de taille 30x20"<<std::endl;
        nbRectW = 30 ;
        nbRectH = 20 ;
        foodCount = 3;
    }
    else{
        std::cout<< "Choix invalide, le jeu va se fermer."<<std::endl;
        return 0;
    }

    int RectW {width / nbRectW}; 
    int RectH {height / nbRectH};
    std::cout<< "quel niveau pour commencer ?"<<std::endl;
    std :: cout<< "1. facile "<<std ::endl;
    std :: cout<< "2. Moyen "<<std ::endl;
    std :: cout<< "3. difficile"<<std ::endl;
    std::cin >> choice;
    std :: cout << "vous avez choisis le niveau : " << choice<<std :: endl;
    Board board{nbRectW, nbRectH , choice-1};
    std::vector<vec2> foods;
    resetFoodList(foods, foodCount, nbRectW, nbRectH, board.getCurrentWalls(),
                  snake.getHead(), snake.getBody());
    float speed {0.1f};
    vec2 previousSnake {snake.getHead()};

    vec2 ghost{9,9};

    float time {0.0f};
    bool running {true};
    float timeGhost {0.0f};
    SetTargetFPS(20);
    
    //boucle de jeu
    while( !WindowShouldClose() && running ){
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        drawList(foods, RectW, RectH, RED);

        time += speed;
        if (IsKeyPressed(KEY_LEFT) && snake.getDirection() != RIGHT)
            snake.setDirection(LEFT);
        else if (IsKeyPressed(KEY_RIGHT) && snake.getDirection() != LEFT)
            snake.setDirection(RIGHT);
        else if (IsKeyPressed(KEY_UP) && snake.getDirection() != BOT)
            snake.setDirection(TOP);
        else if (IsKeyPressed(KEY_DOWN) && snake.getDirection() != TOP)
            snake.setDirection(BOT);

        previousSnake = snake.getHead();
        if (time >= 1.0f){
            snake.move();
            time = 0.0f; 
        }
        if ( timeGhost >= 2.5f){
            ghost = bfs(ghost, snake.getHead(), board);
            timeGhost = 0.0f;
        }
        else{
            timeGhost += speed;
        }

        vec2 snakeHead = snake.getHead();
        if(!snake.getBody().empty() && (previousSnake.x != snakeHead.x || previousSnake.y != snakeHead.y)){
            std::cout << "coordonnées du corps x :"<< previousSnake.x << " coordonnées du corps y :"<< previousSnake.y <<std::endl;
            snake.advanceBody(previousSnake);
        }

        draw(snakeHead, RectW, RectH, GREEN);
        drawList(snake.getBody(), RectW, RectH, GREEN);

        if (isCollide(ghost, snakeHead)){
            std::cout << "le fantôme a attrapé le serpent ! Game Over." << std::endl;
            running = false;
        }

        draw(ghost, RectW, RectH, YELLOW);
        std::size_t eatenFoodIndex = 0;
        bool ateFood = false;
        for (std::size_t i = 0; i < foods.size(); ++i){
            if (isCollide(snakeHead, foods[i])){
                eatenFoodIndex = i;
                ateFood = true;
                break;
            }
        }

        if (ateFood){
            snake.addScore();
            std::cout<< "Nourriture collectée"<<std::endl;

            if (snake.getScore() % 2 == 0 && board.advanceLevel()) {
                std::cout << "Niveau suivant ! Niveau actuel : " << board.getCurrentLevelNumber() << std::endl;
                snake.reset({1, 5});
                ghost = {9,9}; // reset du ghost 
                draw(snake.getHead(), RectW, RectH, GREEN);
                resetFoodList(foods, foodCount, nbRectW, nbRectH, board.getCurrentWalls(),
                              snake.getHead(), snake.getBody());
                std::this_thread::sleep_for(std::chrono::milliseconds(1500));  
            }
            else {
                std::cout << "Nourriture collectée !"<< previousSnake.x << ", " << previousSnake.y << std::endl;
                snake.grow(previousSnake);
                foods.erase(foods.begin() + eatenFoodIndex);
                foods.push_back(spawnFood(nbRectW, nbRectH, board.getCurrentWalls(),
                                          snake.getHead(), snake.getBody(), foods));
            }
        }

        snakeHead = snake.getHead();
        if(board.isWall(snakeHead)){
            std::cout<< "collision avec le mur"<<std::endl;
            running = false;
        }
        drawList(board.getCurrentWalls(), RectW, RectH, BLACK);
        
        for (vec2 b : snake.getBody()){
            if (isCollide(snakeHead,b)){
                std::cout<< "collision avec le corps"<<std::endl;
                std::cout<< " coordonnées x :"<< snakeHead.x << " coordonnées y :"<< snakeHead.y <<std ::endl;
                std::cout<< "coordonnées du corps x :"<< b.x << " coordonnées du corps y :"<< b.y <<std ::endl;
                running = false;
            }
        }

       
       
        //std::cout<< " coordonnées x :"<< snakeHead.x << " coordonnées y :"<< snakeHead.y <<std ::endl;
        
        //simule un tour avec une pause
        EndDrawing();
    }

    //fermeture de la fenetre du jeu
    CloseWindow();
}