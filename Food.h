#pragma once

class Food{
    public:
        int x, y;
        static int size;
        int Color[4]; 
        Food(const int*);
        void displaceToRandom();
        void draw(SDL_Renderer*, SDL_Rect*);
};
