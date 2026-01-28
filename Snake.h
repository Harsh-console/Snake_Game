#pragma once

class Block;

class Snake{
    private:
        std::vector<Block> snake;
    public: 
        int eaten = 0;
        Snake();
        void start();
        void restart();
        static std::pair<int, int> getRandomPosition();
        bool is_hit_wall();
        void changeHeadDir(int newDir);
        void add_new_block();
        bool move();
        bool check_if_food_eaten(int&, int&);
        bool is_eaten_self();
        void draw(SDL_Renderer* , SDL_Rect*);
};

