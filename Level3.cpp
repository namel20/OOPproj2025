#include <iostream>
#include "Level3.hpp"
#include <vector>
#include <SFML/Graphics.hpp>
using namespace std;

void Level3::initializeLevel3(std::vector<Enemy*>& enemies, Pacman& pac, Dot& dot)
{
    // Reset Pacman to Level 3 starting position (using Level 2 reset for now - can be customized)
    pac.resetLevel2();
    
    // For now, use Level 2 play area - can be customized later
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
    
    // Initialize Level 3 dots (using Level 2 dots for now - can be customized)
    dot.initializeLevel2Dots();
    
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
    
    // Draw dots
    dot.drawDot(window, assets, pac);

    // Display score and death at the bottom
    Game a;
    if (mainscreen == true)
    {
        string scoreText = "SCORE: " + to_string(dot.scoregetter()) + "/15"; // Can be customized for Level 3
        string deathText = "DEATHS: " + to_string(death.valueget());
        
        a.renderText(window, scoreText, 20, SCREEN_HEIGHT - 80);
        a.renderText(window, deathText, 20, SCREEN_HEIGHT - 40);
        
        // Level indicator
        string levelText = "LEVEL 3";
        a.renderText(window, levelText, SCREEN_WIDTH - 150, 20);
    }
}

