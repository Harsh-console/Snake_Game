#include<vector>
#include<random>
#include<tuple>
#include<SDL2/SDL.h>
#include<iostream>
#include<utility>
#include "settings.h"
#include "Block.h"
#include "Snake.h"
Snake::Snake(){
    this->start();
}
void Snake::start(){
    Block head;
    this->snake.push_back(head);

}
void Snake::restart(){
    this->snake.clear();
    Block head;
    this->snake.push_back(head);
    eaten = 0;
}
void Snake::changeHeadDir(int newDir){
    if(newDir==STOP || this->snake[0].direction == STOP) {
        this->snake[0].direction = newDir;
        return;
    }
    //prevent the snake for changing direction to opposite of current
    if((newDir^this->snake[0].direction)&1)this->snake[0].direction = newDir;
};
bool Snake::is_hit_wall(){
    return (this->snake[0].x <= 0|| this->snake[0].x + this->snake[0].size >= WIDTH || this->snake[0].y <= 0 || this->snake[0].y + this->snake[0].size >= HEIGHT);
}
void Snake::add_new_block(){
    int n = this->snake.size();
    Block* parent = &(this->snake[n-1]);
    Block new_block{parent->x, parent->y, parent}; 
    this->snake.push_back(new_block);
}
//return true if snake moves successfully, otherwise false
bool Snake::move(){
    //move snake only if the head could move
    if(!(this->snake[0].can_move())) {
        return false;
    }
    int n = this->snake.size();
    for(int i = n-1; i>=0; --i){
        this->snake[i].move();
        if(i) this->snake[i].direction = this->snake[i-1].direction;

    }
    return true;
}

bool Snake::check_if_food_eaten(int& food_x, int& food_y){ // food_x, and food_y must be a lvalue.
    /*
    //we could combine this for loop in moving loop at each iteration, but make them separate for simplicity
    int n = (this->snake).size();
    for(int i = 0; i < n; i++) if((this->snake)[i].x == food_x && (this->snake)[i].y == food_y) {
        eaten++;
        return true;
    }
    return false;
    */
    return (this->snake[0].x == food_x && this->snake[0].y == food_y);
}

bool Snake::is_eaten_self(){
    //O(n) time complexity
    int n = (this->snake).size();
    if(n==2) return false; //since snake of size 2 cannot eat itself.
    for(int i = 1; i < n; i++){
        if(snake[i].x == snake[0].x && snake[i].y == snake[0].y) return true;
    }
    return false;
}
void Snake::draw(SDL_Renderer* renderer, SDL_Rect* rect){
    //SDL_Rect rect = {this->head.x, this->head.y, this->snake[0].size, this->snake[0].size};
    SDL_SetRenderDrawColor(renderer, Block::Color[0], Block::Color[1], Block::Color[2], Block::Color[3]);
    int n = this->snake.size();
    rect->w = this->snake[0].size;
    rect->h = this->snake[0].size;

    for(int i = 0; i < n; i++) {
        rect->x = this->snake[i].x;
        rect->y = this->snake[i].y;
        SDL_RenderFillRect(renderer, rect);
    }
}

