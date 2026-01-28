// add some randomization to void displace and don't take params, or make new function which produces random position like we did in Snake.cpp

#include<cstdlib>
#include<SDL2/SDL.h>
#include "settings.h"
#include "food.h"
int Food::size = SIZE;
Food::Food(const int Color[4]){
    this->Color[0] = Color[0];
    this->Color[1] = Color[1];
    this->Color[2] = Color[2];
    this->Color[3] = Color[3];
}
void Food::displaceToRandom(){
        this->x = ((rand() % (WIDTH-SIZE))/this->size)*this->size; 
        this->y = ((rand() % (HEIGHT-SIZE))/this->size)*this->size;

}
void Food::draw(SDL_Renderer* renderer, SDL_Rect* rect){
    SDL_SetRenderDrawColor(renderer, this->Color[0], this->Color[1], this->Color[2], this->Color[3]);
    rect->x = this->x; rect->y = this->y;
    rect->w = this->size; rect->h = this->size;
    SDL_RenderFillRect(renderer, rect);
}

