#pragma once

#include<SFML/Graphics.hpp>
#include <vector>
#include "pacman.hpp"
#include "pink.hpp"
#include "red.hpp"
#include "purple.hpp"
#include "orange.hpp"
#include "blue.hpp"
#include "death.hpp"
#include "dot.hpp"
#include "game.hpp"

class Level3
{
    private:
        Unit arrow= {{281,401,324,236}, {1000, 100, 120, 120}};
        Death deathCounter;
        bool initialized = false; // Track if Level 3 has been initialized
    public:
        void drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot, Death& death, bool mainscreen);
        void initializeLevel3(std::vector<Enemy*>& enemies, Pacman& pac, Dot& dot); // Initialize all positions for Level 3
};

