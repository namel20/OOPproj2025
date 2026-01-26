#pragma once

#include "unit.hpp"
#include <SFML/Graphics.hpp>

// Pacman inherits from Unit

class Pacman : public Unit 
{
private:
    Unit p = {{305,174,37,40}, {315, 180, 30, 30}};
    static int currentLevel; // Track which level we're on (1, 2 or 3)

    // For smooth movement: current direction while key is held
    sf::Keyboard::Key currentDirection = sf::Keyboard::Unknown;

public:
    // Smooth movement API
    void handleKeyPress(sf::Keyboard::Key key);    // called on KeyPressed
    void handleKeyRelease(sf::Keyboard::Key key);  // called on KeyReleased
    void updateMovement();                         // called every frame

    // Actual movement logic (with all boundary checks)
    void movePacman(sf::Keyboard::Key key);

    void drawPacman(sf::RenderWindow* window, sf::Texture* assets); 
    Unit& pacgetter();
    Unit& pacresetter(Unit& p);
    void freezepacman(sf::Keyboard::Key key);

    void resetLevel2(); // Reset to Level 2 starting position
    void resetLevel3(); // Reset to Level 3 starting position (Start Box)

    static void setLevel(int level);               // Set current level for boundary checking
    static int getLevel() { return currentLevel; } // Get current level
};
