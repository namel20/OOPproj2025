#include "LevelManager.hpp"
#include <iostream>

LevelManager::LevelManager() {
    loadLevel(1);
}

void LevelManager::loadLevel(int levelNumber) {
    walls.clear();

    if (levelNumber == 1)
        loadLevel1();
    else if (levelNumber == 2)
        loadLevel2();
}

void LevelManager::draw(sf::RenderWindow &window) {
    window.draw(levelSprite);
}



//
// ---------------- LEVEL 1 ----------------
//
void LevelManager::loadLevel1() {
    if (!levelTexture.loadFromFile("assets/level1.jpeg")) {
        std::cout << "Failed to load level 1\n";
    }
    levelSprite.setTexture(levelTexture);

    // Put your walls here
    walls.push_back(sf::FloatRect(80, 80, 200, 20));
    // ... and the rest
}



//
// ---------------- LEVEL 2 ----------------
//
void LevelManager::loadLevel2() {
    if (!levelTexture.loadFromFile("assets/level2.png")) {
        std::cout << "Failed to load level 2\n";
    }
    levelSprite.setTexture(levelTexture);

    // Scale image to match window size (800x600 example)
    float scaleX = 800.f / levelTexture.getSize().x;
    float scaleY = 600.f / levelTexture.getSize().y;
    levelSprite.setScale(scaleX, scaleY);

    //
    // ------ Add collision walls for Level 2 ------
    //
    // For now, I add **example walls**.
    // You will tell me where you want exact rectangles & I’ll generate them from the image.
    //

    walls.push_back(sf::FloatRect(30, 30, 740, 20));      // top wall
    walls.push_back(sf::FloatRect(30, 550, 740, 20));     // bottom wall
    walls.push_back(sf::FloatRect(30, 30, 20, 540));      // left wall
    walls.push_back(sf::FloatRect(750, 30, 20, 540));     // right wall

    // Example inside walls (you tell me exact positions later)
    walls.push_back(sf::FloatRect(200, 100, 400, 20));    // inner horizontal
    walls.push_back(sf::FloatRect(200, 200, 20, 300));    // inner vertical
}
