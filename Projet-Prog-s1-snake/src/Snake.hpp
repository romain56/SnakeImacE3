#pragma once

#include "Position.hpp"
#include <vector>

enum Dir{
    RIGHT,LEFT,BOT,TOP
};

//structure de donnees du serpent  
class Snake{
    Position head{1, 2};
    Dir direction{BOT};
    std::vector<Position> body;
    int score{0};

public:
    Position getHead();
    Dir getDirection();
    const std::vector<Position>& getBody();
    int getScore();

    void setDirection(Dir newDirection);
    void move();
    void advanceBody(Position previousHead);
    void grow(Position segment);
    void addScore();
    void reset(Position start = {1, 2}, Dir startDirection = BOT);
};
