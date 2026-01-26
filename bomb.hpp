// #pragma once
// #include "enemy.hpp"
// #include <SFML/Graphics.hpp>

// class Bomb : public Enemy {
// private:
//     sf::Sprite sprite;
//     sf::Texture texture;
//     bool isActive;

// public:
//     Bomb(const sf::IntRect& src,
//          const sf::IntRect& mover,
//          Axis axis,
//          int level1Min,
//          int level1Max,
//          int speed);
    
//     virtual void resetLevel1() override;
//     virtual void resetLevel2() override;
//     virtual void resetLevel3();
    
//     // Override drawEnemy to use bomb sprite
//     virtual void drawEnemy(sf::RenderWindow* window, sf::Texture* assets) override;
    
//     // Bomb-specific functions
//     void activate();
//     void deactivate();
//     bool getIsActive() const { return isActive; }
    
//     // Load bomb texture
//     void loadTexture();
    
//     // Getter for collision
//     Unit& Bombgetter() { return *this; }
    
//     // Check if bomb should cause game over
//     bool shouldGameOver() const { return true; } // Bomb always causes game over
// };
#pragma once
#include "enemy.hpp"
#include <SFML/Graphics.hpp>

class Bomb : public Enemy {
private:
    sf::Sprite sprite;
    sf::Texture texture;
    bool isActive;

public:
    Bomb(const sf::IntRect& src,
         const sf::IntRect& mover,
         Axis axis,
         int level1Min,
         int level1Max,
         int speed);
    
    virtual void resetLevel1() override;
    virtual void resetLevel2() override;
    virtual void resetLevel3() override;
    
    // Match the EXACT signature from Enemy base class
    virtual void drawEnemy(sf::RenderWindow* window, sf::Texture* assets) override;
    
    // Bomb-specific functions
    void activate();
    void deactivate();
    bool getIsActive() const { return isActive; }
    
    // Load bomb texture
    void loadTexture();
    
    // Getter for collision
    Unit& Bombgetter() { return *this; }
    
    // Check if bomb should cause game over
    bool shouldGameOver() const { return true; }
};