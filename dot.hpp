#pragma once

#include "unit.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include "game.hpp"
#include "pacman.hpp"

class Dot 
{
    private:
        bool flag=false;
        std::vector<Unit> dots;
        int score = 0;
        int checkval=0;
    public:
        Dot();
        void initializeDots();
        void initializeLevel1Dots(); // Initialize dots for Level 1
        void initializeLevel2Dots(); // Initialize dots for Level 2
        int drawDot(sf::RenderWindow* window, sf::Texture* assets, Pacman& pac);
        int scoregetter();
        int checkvalgetter();
};
