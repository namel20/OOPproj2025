#include <iostream>
#include "Level2.hpp"
#include <vector>
#include <SFML/Graphics.hpp>
using namespace std;


Level2::Level2() : 
    bomb(sf::IntRect(0, 0, 64, 64),     // src rectangle
         sf::IntRect(600, 300, 32, 32), // mover rectangle
         Enemy::Axis::Vertical,         // axis
         0,                             // level1Min
         0,                             // level1Max
         2)                             // speed (same as ghosts)
{
    // Constructor
     std::cout << "Level2: Bomb constructor called!" << std::endl;
}

void Level2::initializeLevel2(std::vector<Enemy*>& enemies, Pacman& pac, Dot& dot)
{
    // Reset Pacman to Level 2 starting position
    pac.resetLevel2();
    
    int playAreaLeft = 334;
    int playAreaTop = 149;
    int playAreaRight = 844;
    int playAreaBottom = 502;
    
    // Track ghost positions to ensure spacing
    std::vector<std::pair<int, int>> ghostPositions; // Store (x, y) positions
    int minDistance = 120; // Minimum distance between ghosts
    
    // Reset all enemies to Level 2 starting positions with spacing
    int pinkCount = 0; // Track how many pink ghosts we've placed
    int redCount = 0; // Track how many red ghosts we've placed
    int orangeCount = 0; // Track how many orange ghosts we've placed
    for (auto enemy : enemies) {
        if (Red* redEnemy = dynamic_cast<Red*>(enemy)) {
            redCount++;
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                // First red: spawn in left third, second red: spawn in right third
                if (redCount == 1) {
                    randomX = playAreaLeft + 50 + (rand() % ((playAreaRight - playAreaLeft) / 3 - 100));
                } else {
                    randomX = playAreaLeft + 2 * (playAreaRight - playAreaLeft) / 3 + 50 + (rand() % ((playAreaRight - playAreaLeft) / 3 - 100));
                }
                randomY = playAreaTop + 50 + (rand() % (playAreaBottom - playAreaTop - 100));
                
                // Check distance from other ghosts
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
            
            // Set position using the new method
            redEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
        else if (Pink* pinkEnemy = dynamic_cast<Pink*>(enemy)) {
            // For pink ghosts, space them out - first in left half, second in right half
            pinkCount++;
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                // First pink: spawn in left half, second pink: spawn in right half
                if (pinkCount == 1) {
                    randomX = playAreaLeft + 50 + (rand() % ((playAreaRight - playAreaLeft) / 2 - 100));
                } else {
                    randomX = playAreaLeft + (playAreaRight - playAreaLeft) / 2 + 50 + (rand() % ((playAreaRight - playAreaLeft) / 2 - 100));
                }
                randomY = playAreaTop + 100 + (rand() % (playAreaBottom - playAreaTop - 200));
                
                // Check distance from other ghosts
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
            
            // Set position using the new method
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
                
                // Check distance from other ghosts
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
            
            // Set position using the new method
            purpleEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
        else if (Orange* orangeEnemy = dynamic_cast<Orange*>(enemy)) {
            orangeCount++;
            int randomX, randomY;
            bool positionValid = false;
            int attempts = 0;
            
            while (!positionValid && attempts < 100) {
                // First orange: spawn in middle third, second orange: spawn in different area
                if (orangeCount == 1) {
                    randomX = playAreaLeft + (playAreaRight - playAreaLeft) / 3 + 50 + (rand() % ((playAreaRight - playAreaLeft) / 3 - 100));
                } else {
                    randomX = playAreaLeft + 50 + (rand() % ((playAreaRight - playAreaLeft) / 2 - 100));
                }
                randomY = playAreaTop + 150 + (rand() % (playAreaBottom - playAreaTop - 300));
                
                // Check distance from other ghosts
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
            
            // Set position using the new method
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
                
                // Check distance from other ghosts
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
            
            // Set position using the new method
            blueEnemy->setLevel2Position(randomX, randomY);
            ghostPositions.push_back({randomX, randomY});
        }
    }
    
    // Initialize Level 2 dots
    dot.initializeLevel2Dots();

    bomb.resetLevel2();
    std::cout << "Level2: Bomb initialized at position (" 
              << bomb.Bombgetter().moverRect.left << ", " 
              << bomb.Bombgetter().moverRect.top << ")" << std::endl;
    
    
    
    initialized = true;
}
void Level2::drawObjects(sf::RenderWindow* window, sf::Texture* assets,std::vector<Enemy*>& enemies, Pacman& pac,Dot& dot,Death& death,bool mainscreen)
{
    const int SCREEN_HEIGHT = 657;
    const int SCREEN_WIDTH = 1179;
    
    // Initialize Level 2 positions on first call
    if (!initialized && mainscreen) {
        initializeLevel2(enemies, pac, dot);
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
                pac.resetLevel2(); // Reset to Start Box
                cout<<"Red collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Blue* BlueEnemy = dynamic_cast<Blue*>(enemy)) {
            if (pac.pacgetter().checkCollision(BlueEnemy->Bluegetter())) {
                pac.resetLevel2(); // Reset to Start Box
                cout<<"Blue collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Orange* OrangeEnemy = dynamic_cast<Orange*>(enemy)) {
            if (pac.pacgetter().checkCollision(OrangeEnemy->Orangegetter())) {
                pac.resetLevel2(); // Reset to Start Box
                cout<<"Orange collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Pink* PinkEnemy = dynamic_cast<Pink*>(enemy)) {
            if (pac.pacgetter().checkCollision(PinkEnemy->pinkgetter())) {
                pac.resetLevel2(); // Reset to Start Box
                cout<<"Pink collision"<<endl;
                ++death;
                death.display();
            }
        }

        if (Purple* PurpleEnemy = dynamic_cast<Purple*>(enemy)) {
            if (pac.pacgetter().checkCollision(PurpleEnemy->purplegetter())) {
                pac.resetLevel2(); // Reset to Start Box
                cout<<"Purple collision"<<endl;
                ++death;
                death.display();
            }
        }
    }
    
    // FIX: MOVE BOMB CODE HERE - OUTSIDE THE ENEMY LOOP!
    bomb.drawEnemy(window, assets);
    if (pac.pacgetter().checkCollision(bomb.Bombgetter())) {
        cout << "BOMB EXPLOSION! GAME OVER!" << endl;
        // Set deaths to maximum (8) to trigger game over screen
        for (int i = death.valueget(); i <= 8; i++) {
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
        string scoreText = "SCORE: " + to_string(dot.scoregetter()) + "/15"; // Changed to 15
        string deathText = "DEATHS: " + to_string(death.valueget());
        
        a.renderText(window, scoreText, 20, SCREEN_HEIGHT - 80);
        a.renderText(window, deathText, 20, SCREEN_HEIGHT - 40);
        
        // Level indicator with bomb warning
        string levelText = "LEVEL 2 - BOMB!";
        a.renderText(window, levelText, SCREEN_WIDTH - 200, 20);
    }
}