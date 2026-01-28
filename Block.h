#pragma once

/*
   For static data members, a declaration without a definition will cause a linker error.
   Non-integral static data members initialized in the class definition must be constexpr
*/

class Block{
    public:
        int x, y;
        static int size;
        int direction;
        static constexpr int Color[4] = {122, 0, 225, 255};
        Block* parent = nullptr;
        
        Block(std::pair<int, int>& , Block*);
        Block(int, int, Block*);
        Block();
        void move();
        bool is_inside_screen(int, int);
        void displaceToRandom();
        bool can_move();
};
