#pragma once

#include <SFML/Graphics.hpp>

//this is Base class

class Unit 
{
    public:
        sf::IntRect srcRect, moverRect;
        bool checkCollision(const Unit& other) const;
};
