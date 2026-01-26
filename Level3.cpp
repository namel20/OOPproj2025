#include <iostream>
#include "Level3.hpp"
#include <vector>
#include <SFML/Graphics.hpp>
using namespace std;
Level3::Level3() : 
    bomb1(sf::IntRect(0, 0, 64, 64),     // src rectangle for bomb1
          sf::IntRect(400, 200, 32, 32), // START position 1
          Enemy::Axis::Horizontal,       // axis - bomb1 moves HORIZONTALLY
          0,                             // level1Min
          0,                             // level1Max
          3),                            // MEDIUM speed
    bomb2(sf::IntRect(0, 0, 64, 64),     // src rectangle for bomb2
          sf::IntRect(700, 400, 32, 32), // START position 2 (different from bomb1)
          Enemy::Axis::Vertical,         // axis - bomb2 moves VERTICALLY
          0,                             // level1Min
          0,                             // level1Max
          3)                             // MEDIUM speed
{
    std::cout << "Level3: Two moving bombs constructor called!" << std::endl;
    std::cout << "Bomb1 at: (" << bomb1.Bombgetter().moverRect.left << ", " 
              << bomb1.Bombgetter().moverRect.top << ") moving HORIZONTALLY" << std::endl;
    std::cout << "Bomb2 at: (" << bomb2.Bombgetter().moverRect.left << ", " 
              << bomb2.Bombgetter().moverRect.top << ") moving VERTICALLY" << std::endl;
}

void Level3::initializeLevel3(std::vector<Enemy*>& enemies, Pacman& pac, Dot& dot)
{
    // Reset Pacman to Level 3 starting position (inside Level 3 Start Box)
    pac.resetLevel3();
    
    // Level 3 middle play area (ghosts + dots)
    int playAreaLeft = 334;
    int playAreaTop = 149;
    int playAreaRight = 844;
    int playAreaBottom = 502;
    
    // Track ghost positions to ensure spacing
    std::vector<std::pair<int, int>> ghostPositions;
    int minDistance = 120;
    
    // Reset all enemies to Level 3 starting positions with spacing
    int pinkCount = 0;
    int redCount = 0;
    int orangeCount = 0;
    
    for (auto enemy : enemies) {
        if (Red* redEnemy = dynamic_cast<Red*>(enemy)) {
            redCount++;
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                if (redCount == 1) {
                    randomX = playAreaLeft + 50 + (rand() % ((playAreaRight - playAreaLeft) / 3 - 100));
                } else {
                    randomX = playAreaLeft + 2 * (playAreaRight - playAreaLeft) / 3 + 50 + (rand() % ((playAreaRight - playAreaLeft) / 3 - 100));
                }
                randomY = playAreaTop + 50 + (rand() % (playAreaBottom - playAreaTop - 100));
                
                positionValid = true;
                for (auto& pos : ghostPositions) {
                    int dx = randomX - pos.first;
                    int dy = randomY - pos.second;
                    int distanceSquared = dx*dx + dy*dy;
                    if (distanceSquared < minDistance * minDistance) {
                        positionValid = false;
                        break;
                    }
                }
                attempts++;
            }
            
            redEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
        else if (Pink* pinkEnemy = dynamic_cast<Pink*>(enemy)) {
            pinkCount++;
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                if (pinkCount == 1) {
                    randomX = playAreaLeft + 50 + (rand() % ((playAreaRight - playAreaLeft) / 2 - 100));
                } else {
                    randomX = playAreaLeft + (playAreaRight - playAreaLeft) / 2 + 50 + (rand() % ((playAreaRight - playAreaLeft) / 2 - 100));
                }
                randomY = playAreaTop + 100 + (rand() % (playAreaBottom - playAreaTop - 200));
                
                positionValid = true;
                for (auto& pos : ghostPositions) {
                    int dx = randomX - pos.first;
                    int dy = randomY - pos.second;
                    int distanceSquared = dx*dx + dy*dy;
                    if (distanceSquared < minDistance * minDistance) {
                        positionValid = false;
                        break;
                    }
                }
                attempts++;
            }
            
            pinkEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
        else if (Purple* purpleEnemy = dynamic_cast<Purple*>(enemy)) {
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                randomX = playAreaLeft + 150 + (rand() % (playAreaRight - playAreaLeft - 300));
                randomY = playAreaTop + 150 + (rand() % (playAreaBottom - playAreaTop - 300));
                
                positionValid = true;
                for (auto& pos : ghostPositions) {
                    int dx = randomX - pos.first;
                    int dy = randomY - pos.second;
                    int distanceSquared = dx*dx + dy*dy;
                    if (distanceSquared < minDistance * minDistance) {
                        positionValid = false;
                        break;
                    }
                }
                attempts++;
            }
            
            purpleEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
        else if (Orange* orangeEnemy = dynamic_cast<Orange*>(enemy)) {
            orangeCount++;
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                if (orangeCount == 1) {
                    randomX = playAreaLeft + (playAreaRight - playAreaLeft) / 3 + 50 + (rand() % ((playAreaRight - playAreaLeft) / 3 - 100));
                } else {
                    randomX = playAreaLeft + 50 + (rand() % ((playAreaRight - playAreaLeft) / 2 - 100));
                }
                randomY = playAreaTop + 150 + (rand() % (playAreaBottom - playAreaTop - 300));
                
                positionValid = true;
                for (auto& pos : ghostPositions) {
                    int dx = randomX - pos.first;
                    int dy = randomY - pos.second;
                    int distanceSquared = dx*dx + dy*dy;
                    if (distanceSquared < minDistance * minDistance) {
                        positionValid = false;
                        break;
                    }
                }
                attempts++;
            }
            
            orangeEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
        else if (Blue* blueEnemy = dynamic_cast<Blue*>(enemy)) {
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                randomX = playAreaLeft + 250 + (rand() % (playAreaRight - playAreaLeft - 500));
                randomY = playAreaTop + 250 + (rand() % (playAreaBottom - playAreaTop - 500));
                
                positionValid = true;
                for (auto& pos : ghostPositions) {
                    int dx = randomX - pos.first;
                    int dy = randomY - pos.second;
                    int distanceSquared = dx*dx + dy*dy;
                    if (distanceSquared < minDistance * minDistance) {
                        positionValid = false;
                        break;
                    }
                }
                attempts++;
            }
            
            blueEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
    }
    
    // Initialize Level 3 dots (20 dots inside middle play area)
    dot.initializeLevel3Dots();
    bomb1.resetLevel3();
    bomb2.resetLevel3();
    bomb1.Bombgetter().moverRect.left = 400;  // Left side
    bomb1.Bombgetter().moverRect.top = 250;   // Middle vertically
    // Bomb1 moves horizontally by default (set in constructor)
    
    bomb2.Bombgetter().moverRect.left = 700;  // Right side  
    bomb2.Bombgetter().moverRect.top = 300;   // Middle vertically
    // Bomb2 moves vertically by default (set in constructor)
    
    std::cout << "=== LEVEL 3 MOVING BOMBS ===" << std::endl;
    std::cout << "Bomb1: Starting at (" << bomb1.Bombgetter().moverRect.left << ", " 
              << bomb1.Bombgetter().moverRect.top << ") moving HORIZONTALLY" << std::endl;
    std::cout << "Bomb2: Starting at (" << bomb2.Bombgetter().moverRect.left << ", " 
              << bomb2.Bombgetter().moverRect.top << ") moving VERTICALLY" << std::endl;
    initialized = true;
}

void Level3::drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot,Death& death,bool mainscreen)
{
    const int SCREEN_HEIGHT = 657;
    const int SCREEN_WIDTH = 1179;
    
    // Initialize Level 3 positions on first call
    if (!initialized && mainscreen) {
        initializeLevel3(enemies, pac, dot);
    }

    // Drawing arrow keys to screen
    if(assets != nullptr)
    {
        sf::Sprite arrowSprite;
        arrowSprite.setTexture(*assets);
        arrowSprite.setTextureRect(arrow.srcRect);
        arrowSprite.setPosition(arrow.moverRect.left, arrow.moverRect.top);
        window->draw(arrowSprite);
    }

    // Draw pacman
    pac.drawPacman(window, assets);  

    // Draw enemies and check collisions
    for (auto enemy : enemies) {
        enemy->drawEnemy(window, assets);

        if (Red* redEnemy = dynamic_cast<Red*>(enemy)) {
            if (pac.pacgetter().checkCollision(redEnemy->redgetter())) {
                // Level 3: respawn Pac-Man in Level 3 Start Box
                pac.resetLevel3();
                cout<<"Red collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Blue* BlueEnemy = dynamic_cast<Blue*>(enemy)) {
            if (pac.pacgetter().checkCollision(BlueEnemy->Bluegetter())) {
                pac.resetLevel3();
                cout<<"Blue collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Orange* OrangeEnemy = dynamic_cast<Orange*>(enemy)) {
            if (pac.pacgetter().checkCollision(OrangeEnemy->Orangegetter())) {
                pac.resetLevel3();
                cout<<"Orange collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Pink* PinkEnemy = dynamic_cast<Pink*>(enemy)) {
            if (pac.pacgetter().checkCollision(PinkEnemy->pinkgetter())) {
                pac.resetLevel3();
                cout<<"Pink collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Purple* PurpleEnemy = dynamic_cast<Purple*>(enemy)) {
            if (pac.pacgetter().checkCollision(PurpleEnemy->purplegetter())) {
                pac.resetLevel3();
                cout<<"Purple collision"<<endl;
                ++death;
                death.display();
            }
        }
    }
     bomb1.drawEnemy(window, assets);
    bomb2.drawEnemy(window, assets);


     if (pac.pacgetter().checkCollision(bomb1.Bombgetter())) {
        cout << "BOMB 1 EXPLOSION! GAME OVER!" << endl;
        // Set deaths to maximum to trigger game over screen
        for (int i = death.valueget(); i <= 10; i++) {  // Level 3 death limit is 10
            ++death;
        }
        death.display();
    }
    
    // Check bomb2 collision
    if (pac.pacgetter().checkCollision(bomb2.Bombgetter())) {
        cout << "BOMB 2 EXPLOSION! GAME OVER!" << endl;
        // Set deaths to maximum to trigger game over screen
        for (int i = death.valueget(); i <= 10; i++) {  // Level 3 death limit is 10
            ++death;
        }
        death.display();
    }
    
    
    // Draw dots
    dot.drawDot(window, assets, pac);

    // Display score and death at the bottom
    Game a;
    if (mainscreen == true)
    {
        string scoreText = "SCORE: " + to_string(dot.scoregetter()) + "/20"; // Level 3 has 20 dots
        string deathText = "DEATHS: " + to_string(death.valueget());
        
        a.renderText(window, scoreText, 20, SCREEN_HEIGHT - 80);
        a.renderText(window, deathText, 20, SCREEN_HEIGHT - 40);
        
        // Level indicator
        string levelText = "LEVEL 3";
        a.renderText(window, levelText, SCREEN_WIDTH - 150, 20);
    }
}

