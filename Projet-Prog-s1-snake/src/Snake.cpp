#include "Snake.hpp"
#include <cstddef>



Position Snake::getHead(){
    return head;
}

Dir Snake::getDirection(){
    return direction;
}

const std::vector<Position>& Snake::getBody(){
    return body;
}

int Snake::getScore(){
    return score;
}

void Snake::setDirection(Dir newDirection){
    direction = newDirection;
}

void Snake::move(){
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

//actualise la position du corps et le fait avancer
void Snake::advanceBody(Position previousHead){
    for (std::size_t i = body.size(); i > 1; --i){
        body[i - 1] = body[i - 2];
    }
    if (!body.empty()){
        body[0] = previousHead;
    }
}

void Snake::grow(Position segment){
    body.push_back(segment);
}

void Snake::addScore(){
    score++;
}

void Snake::reset(Position start, Dir startDirection){
    head = start;
    body.clear();
    direction = startDirection;
}
