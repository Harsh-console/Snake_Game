#include<vector>
#include<cstdlib>
#include<iostream>
#include "settings.h"
#include "Block.h"

int Block::size = SIZE;
Block::Block(std::pair<int, int>& pos, Block* parent){
    this->x = pos.first;
    this->y = pos.second;
    this->parent = parent;
}
Block::Block(int x, int y, Block* parent){
    this->x = x;
    this->y = y;
    this->parent = parent;
}
Block::Block(){
    this->x = 0; this->y = 0;
    this->displaceToRandom();
    this->direction = STOP;
}
void Block::move(){
    switch(this->direction){
        case STOP: return;
        case UP : this->y -= this->size; return;
        case RIGHT : this->x += this->size; return;
        case DOWN : this->y += this->size; return;
        case LEFT : this->x -= this->size; return;
    }
}
bool Block::is_inside_screen(int x, int y){
    return (x >= 0 && x <= WIDTH - SIZE && y >= 0 && y <= HEIGHT - SIZE);
}
void Block::displaceToRandom(){
    this->x = ((rand() % (WIDTH - SIZE))/this->size)*this->size;
    this->y = ((rand() % (HEIGHT - SIZE))/this->size)*this->size;
}
bool Block::can_move(){
    switch(this->direction){
        case STOP : return true;
        case UP : return is_inside_screen(this->x, this->y - SIZE);
        case RIGHT : return is_inside_screen(this->x + SIZE, this->y);
        case DOWN : return is_inside_screen(this->x, this->y + SIZE);
        case LEFT : return is_inside_screen(this->x - SIZE, this->y);
    }
    return true; // just to ignore Warning
}
