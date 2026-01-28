#include<SDL2/SDL.h>
#include<vector>
#include<random>
#include<tuple>
#include<iostream>
#include "Food.h"
#include "Block.h"
#include "Snake.h"
#include "settings.h"
int main(int argc, char* argv[]){
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("snake game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    bool running = true;
    SDL_Event event;

    Snake snake;
    SDL_Rect rect {0, 0, SIZE, SIZE};

    Food food(DEFAULT_FOOD_COLOR);
    food.displaceToRandom();
    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT)
                running = false;
            switch(event.type){
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_KEYDOWN:
                    {
                        switch(event.key.keysym.sym){
                            case SDLK_UP:
                                snake.changeHeadDir(UP);
                                break;
                            case SDLK_RIGHT:
                                snake.changeHeadDir(RIGHT);
                                break;
                            case SDLK_DOWN:
                                snake.changeHeadDir(DOWN);
                                break;
                            case SDLK_LEFT:
                                snake.changeHeadDir(LEFT);
                                break;
                        }
                    }
                    break;
            }
        }
        //Clear the Screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        //Update Snake Position
        snake.move();
        //check if food is eaten
        if(snake.check_if_food_eaten(food.x, food.y)){
            snake.add_new_block();
            food.displaceToRandom();
            snake.eaten++;
        }
        //check if snake is eaten
        if(snake.is_eaten_self()|| snake.is_hit_wall()){
            snake.restart();
            food.displaceToRandom();
            snake.eaten = 0;
        }
        //draw Snake
        snake.draw(renderer, &rect);
        food.draw(renderer, &rect);

        //Update the Screen
        SDL_RenderPresent(renderer);
        SDL_Delay(60); //in milliseconds
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
