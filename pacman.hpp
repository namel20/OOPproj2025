#pragma once

#include "unit.hpp"
#include <SFML/Graphics.hpp>

//Pacman inherits from Unit

class Pacman : public Unit 
{
    private:
        Unit p = {{305,174,37,40}, {315, 180, 30, 30}};
        static int currentLevel; // Track which level we're on (1 or 2)
    public:
        void movePacman(sf::Keyboard::Key key);
        void drawPacman(sf::RenderWindow* window, sf::Texture* assets); 
        Unit& pacgetter();
        Unit& pacresetter( Unit& p );
        void freezepacman(sf::Keyboard::Key key);
        void resetLevel2(); // Reset to Level 2 starting position
        static void setLevel(int level); // Set current level for boundary checking
        static int getLevel() { return currentLevel; } // Get current level
};
