#pragma once

#include <SFML/Graphics.hpp>
#include "game.hpp"

class Death
{
    private:
        int value;
    public:
        void operator++();
        void display();
        Death();

        int valueget();
        void reset(); // Reset death counter to 0
};
