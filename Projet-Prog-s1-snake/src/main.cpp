#include <iostream>
#include <limits>
#include <vector>
#include <random>
#include <optional>
#include <terminal_ctrl.hpp>
#include <chrono>
#include <thread>
#include <raylib.h>
#include "Position.hpp"
#include "Snake.hpp"


//class board pour représenter la grille
class Board{
    int width;
    int height;
    std::vector<std::vector<Position>> allWalls;
    std::vector<std::vector<std::vector<int>>> allLvl;
    std::size_t currentLvl;

public:
    Board(int width, int height, int choice)
        : width(width),
          height(height)
    {
        //ajout de quel niveau choisir pour commencer
        currentLvl = choice;
        allWalls.push_back({});
        allWalls.push_back({});
        allWalls.push_back({});
        allLvl.push_back({});
        allLvl.push_back({});
        allLvl.push_back({});

        for (int y = 0; y < height; ++y){

            //création des 3 niveaux
            std::vector<int> firstRow;
            std::vector<int> secondRow;
            std::vector<int> thirdRow;
            for (int x = 0; x < width; ++x){

                //ajoute en fonctiondu niveau des murs. plus le niveau est dur plus il y a des murs 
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

    //getter et setter
    int getWidth() { return width; }
    int getHeight() { return height; }
    std::size_t getCurrentLevelNumber() { return currentLvl + 1; }
    std::size_t getLevelCount() { return allLvl.size(); }
    bool hasNextLevel() { return currentLvl + 1 < allLvl.size(); }
    void setCurrentLevelNumber(int i) { currentLvl = i; }

    const std::vector<Position>& getCurrentWalls() {
        return allWalls[currentLvl];
    }

    const std::vector<std::vector<int>>& getCurrentLevel() const {
        return allLvl[currentLvl];
    }


    //avance le niveau en parallèle de verifier si il faut l'avancé pour aller plus vite
    bool advanceLevel(){
        if (!hasNextLevel()){
            return false;
        }
        currentLvl++;
        return true;
    }

    //retourne si une position est celle d'un mur
    bool isWall(Position position){
        if (position.x < 0 || position.x >= width ||
            position.y < 0 || position.y >= height){
            return true;
        }
        for (Position wall : allWalls[currentLvl]){
            if (position.x == wall.x && position.y == wall.y){
                return true;
            }
        }
        return false;
    }
};

bool isCollide(Position c1, Position c2){
    return c1.x == c2.x && c1.y == c2.y;
}

bool isCollideList(Position c, std :: vector<Position> ListBlock){
    for(Position b : ListBlock ){
        if (isCollide(c,b)){
            return true;
        }
    }
    return false;
}

//affiche dans l'interface Raylib
void draw(Position p , int RectW, int RectH, Color color){
    DrawRectangle( RectW * int(p.x) ,  RectH * int(p.y) , RectW, RectH, color);
}

void drawList( std :: vector<Position> ListP , int RectW , int RectH , Color color){
    for(Position p : ListP ){
        DrawRectangle( RectW * int(p.x) ,  RectH * int(p.y) , RectW, RectH, color);
    }
}

//fonction pour la génération de mur aléatoire
bool existPath(Position c1, Position c2, Board& board){
    std::vector<std::vector<bool>> visited(
        board.getHeight(), std::vector<bool>(board.getWidth(), false)
    );
    for (int y = 0; y < board.getHeight(); ++y){
        for (int x = 0; x < board.getWidth(); ++x){
            visited[y][x] = board.isWall({x, y});
        }
    }

    std::vector<Position> queue;
    queue.push_back(c1);
    while( queue.size()>0 ){
        Position head = queue[0];
        queue.erase(queue.begin());
        Position current = head;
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

//generateur aleatoire de mur a finir
Position wallGenerator( int nbRectW, int nbRectH, Position snake, Position apple){
    return snake;
}


//parcours le premier chemin le plus rapide entre le ghost et le snake
Position bfs(Position ghost, Position snake, Board& board){
    //le code a été réaliser par mes soins sans observer un code plus optimal en ligne il n'est peut etre pas parfait.

    //créer la liste de booleen en une ligne de Width et height en taille tous faux car non visité au départ
    std::vector<std::vector<bool>> visited(
        board.getHeight(), std::vector<bool>(board.getWidth(), false)
    );
    for (int y = 0; y < board.getHeight(); ++y){
        for (int x = 0; x < board.getWidth(); ++x){
            visited[y][x] = board.isWall({x, y});
        }
    }
    //créer la liste de parents en une ligne de Width et height non visité au depart
    std::vector<std::vector<Position>> parent(
        board.getHeight(), std::vector<Position>(board.getWidth(), {-1, -1})
    );
    std::vector<Position> queue;
   
    //ajoute le premier element de queue le fantome (le depart de la recherche)
    queue.push_back(ghost);
    visited[ghost.y][ghost.x] = true;

    //va chercher jusqu'a avoir visiter chaque case 
    while( queue.size()>0 ){
        Position head = queue[0];
        queue.erase(queue.begin());
        Position current = head;

        //regarde autour de chaque point si le serpent s'y trouve sinon faire pareil avec ses voisins bon deja visité
        for(int i=-1; i<=1; i++ ){
            for(int j=-1; j<=1; j++ ){
                current.x = head.x + i;
                current.y = head.y + j;
                if (!board.isWall(current)){

                    //s'il n'est pas un mur et n'est pas vivisté alors on peut regarder si c'est le serpent(on a finit) ou sinon l'ajouter au élément a visisté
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

Position spawnFood(int nbRectW, int nbRectH, std::vector<Position> walls, Position snake,
                   std::vector<Position> snakeBody, std::vector<Position> foods) {
    Position food;

    //replace la nourriture tant qu'elle ne gene pas
    do {
        food.x = rand() % (nbRectW - 6) + 3;
        food.y = rand() % (nbRectH - 6) + 3;
    } while (isCollideList(food, snakeBody) || isCollide(food, snake) ||
             isCollideList(food, walls) || isCollideList(food, foods));
    return food;
}

//remet la liste de nourrture a O et les replaces chacun
void resetFoodList(std::vector<Position>& foods, int foodCount, int nbRectW, int nbRectH,
                   std::vector<Position> walls, Position snake, std::vector<Position> snakeBody) {
    foods.clear();
    //remet la liste de nourrture a O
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
    
    
    // demande a l'utilisateur jusqu'a ce qu'il entre une donnée valide(un chiffre entre 1 et 3)
    int choice{};
    bool validChoice {false};
    while (!validChoice){
        std :: cout<< "Choisissez la taille du plateau :"<<std ::endl;
        std :: cout<< "1. Petit (15x15)"<<std ::endl;
        std :: cout<< "2. Moyen (20x20)"<<std ::endl;
        std :: cout<< "3. Grand (30x20)"<<std ::endl;
        std::cin >> choice;
        if (choice >= 1 && choice <= 3){
            validChoice = true;
        }
        else{
            std::cout << "Saisie invalide. Entrez un choix entre 1 et 3." << std::endl;
        }
        std::cin.clear(); //reset 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    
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

    int RectW {width / nbRectW}; 
    int RectH {height / nbRectH};

    // demande a l'utilisateur jusqu'a ce qu'il entre une donnée valide(un chiffre entre 1 et 3)
    validChoice = false;
    while (!validChoice){
        std::cout<< "quel niveau pour commencer ?"<<std::endl;
        std :: cout<< "1. facile "<<std ::endl;
        std :: cout<< "2. Moyen "<<std ::endl;
        std :: cout<< "3. difficile"<<std ::endl;
        std::cin >> choice;
        if ( choice >= 1 && choice <= 3){
            validChoice = true;
        }
        else{
            std::cout << "Saisie invalide. Entrez un niveau entre 1 et 3." << std::endl;
        }
        std::cin.clear(); //reset
        std::cin.ignore(); // ignore the rest of the line
    }
    std :: cout << "vous avez choisis le niveau : " << choice<<std :: endl;
    Board board{nbRectW, nbRectH , choice-1};
    std::vector<Position> foods;

    //replace pour la premiere fois les pommes
    resetFoodList(foods, foodCount, nbRectW, nbRectH, board.getCurrentWalls(),
                  snake.getHead(), snake.getBody());
    float speed {0.1f};
    Position previousSnake {snake.getHead()};

    Position ghost{9,9};

    float time {0.0f};
    bool running {true};
    float timeGhost {0.0f};
    SetTargetFPS(20);
    
    //boucle de jeu
    while( !WindowShouldClose() && running ){
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        drawList(foods, RectW, RectH, RED);


        //change de direction le serpent
        time += speed;
        if (IsKeyPressed(KEY_LEFT) && snake.getDirection() != RIGHT)
            snake.setDirection(LEFT);
        else if (IsKeyPressed(KEY_RIGHT) && snake.getDirection() != LEFT)
            snake.setDirection(RIGHT);
        else if (IsKeyPressed(KEY_UP) && snake.getDirection() != BOT)
            snake.setDirection(TOP);
        else if (IsKeyPressed(KEY_DOWN) && snake.getDirection() != TOP)
            snake.setDirection(BOT);


        //actualise les positions a un temps données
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

        //actualise les positions du corps
        Position snakeHead = snake.getHead();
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


        //verifie les collisions entre chaque nourriture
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


        //actualise le corps, le niveau et le score si le snake a manger la pomme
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


        //gere les collisions avec les murs 
        snakeHead = snake.getHead();
        if(board.isWall(snakeHead)){
            std::cout<< "collision avec le mur"<<std::endl;
            running = false;
        }
        drawList(board.getCurrentWalls(), RectW, RectH, BLACK);
        
        //gere les collisions avec le corps du seerpent
        for (Position b : snake.getBody()){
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
    std::cout << "fin de partie, score final : " << snake.getScore() << std::endl;
}