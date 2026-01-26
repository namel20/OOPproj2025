#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "enemy.hpp"
#include "pacman.hpp"
#include "dot.hpp"
#include "death.hpp"

class Level
{
public:
    virtual ~Level() {}

    // Every level MUST draw its own objects
    virtual void drawObjects(
        sf::RenderWindow* window,
        sf::Texture* assets,
        std::vector<Enemy*>& enemies,
        Pacman& pac,
        Dot& dot,
        Death& death,
        bool mainscreen
    ) = 0;  // pure virtual: MUST be overridden
};
