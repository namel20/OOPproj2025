#include "pacman.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Static member initialization
int Pacman::currentLevel = 1; // Default to Level 1



// =====================================================
//  SMOOTH MOVEMENT - NEW FUNCTIONS
// =====================================================

// Called when a key is PRESSED
void Pacman::handleKeyPress(sf::Keyboard::Key key)
{
    // store the direction being held down
    currentDirection = key;

    // attempt immediate movement
    movePacman(key);
}

// Called when a key is RELEASED
void Pacman::handleKeyRelease(sf::Keyboard::Key key)
{
    // If the released key is the current active direction → stop movement
    if (currentDirection == key)
        currentDirection = sf::Keyboard::Unknown;
}

// Called every frame by game.cpp
void Pacman::updateMovement()
{
    if (currentDirection != sf::Keyboard::Unknown)
    {
        movePacman(currentDirection);
    }
}



// =====================================================
//  ORIGINAL movePacman() — YOUR FULL BOUNDARY CHECK CODE
// =====================================================

void Pacman::movePacman(sf::Keyboard::Key key) {

    int newX = p.moverRect.left;
    int newY = p.moverRect.top;

    if (key == sf::Keyboard::Up) {
        newY -= 4;
        bool hitBoundary = false;
        
        if (currentLevel == 1) {
            if (((newX > 247 && newX < 398) && (newY < 124)) || 
                ((newX > 360 && newX < 930) && (newY < 225))) {
                hitBoundary = true;
            }
        } 
        else if (currentLevel == 2) {
            if (newY < 148) {
                hitBoundary = true;
            }
            if (newX >= 334 && newX + p.moverRect.width <= 844 && newY < 149) {
                hitBoundary = true;
            }
        } 
        else if (currentLevel == 3) {
            int pacWidth  = p.moverRect.width;
            int pacHeight = p.moverRect.height;

            int startLeft = 215;
            int startTop  = 254;
            int startRight = 319;

            int finishLeft = 865;
            int finishTop  = 254;

            int playLeft   = 334;
            int playTop    = 149;
            int playRight  = 844;

            if (p.moverRect.left + pacWidth > startLeft &&
                p.moverRect.left < startRight &&
                p.moverRect.top >= startTop &&
                newY < startTop) {
                hitBoundary = true;
            }

            if (p.moverRect.left + pacWidth > finishLeft &&
                p.moverRect.left < finishLeft + pacWidth &&
                p.moverRect.top >= finishTop &&
                newY < finishTop) {
                hitBoundary = true;
            }

            bool inStartBox =
                (p.moverRect.left + pacWidth > startLeft &&
                 p.moverRect.left < startRight &&
                 p.moverRect.top + pacHeight > startTop &&
                 p.moverRect.top < startTop + (394 - 254));

            bool inFinishBox =
                (p.moverRect.left + pacWidth > finishLeft &&
                 p.moverRect.left < finishLeft + (959 - 865) &&
                 p.moverRect.top + pacHeight > finishTop &&
                 p.moverRect.top < finishTop + (394 - 254));

            bool inPlayAreaHoriz =
                (p.moverRect.left + pacWidth > playLeft &&
                 p.moverRect.left < playRight);

            if (!inStartBox && !inFinishBox && inPlayAreaHoriz && newY < playTop) {
                hitBoundary = true;
            }
        }
        
        if (!hitBoundary)
            p.moverRect.top = newY;

    }


    else if (key == sf::Keyboard::Down) {

        newY += 4;
        bool hitBoundary = false;
        
        if (currentLevel == 1) {
            if (((newX > 247 && newX < 788) && (newY > 372)) || 
                ((newX > 788 && newX < 930) && (newY > 474))) {
                hitBoundary = true;
            }
        } 
        else if (currentLevel == 2) {
            if (newY + p.moverRect.height > 510) {
                hitBoundary = true;
            }
            if (newX >= 171 && newX <= 319 && newY + p.moverRect.height > 469) {
                hitBoundary = true;
            }
            if (newX >= 334 && newX + p.moverRect.width <= 844 && newY + p.moverRect.height > 502) {
                hitBoundary = true;
            }
        } 
        else if (currentLevel == 3) {
            int pacWidth  = p.moverRect.width;
            int pacHeight = p.moverRect.height;

            int startLeft   = 215;
            int startBottom = 394;
            int startRight  = 319;

            int finishLeft   = 865;
            int finishBottom = 394;

            int playLeft   = 334;
            int playBottom = 502;

            if (p.moverRect.left + pacWidth > startLeft &&
                p.moverRect.left < startRight &&
                p.moverRect.top + pacHeight <= startBottom &&
                newY + pacHeight > startBottom) {
                hitBoundary = true;
            }

            if (p.moverRect.left + pacWidth > finishLeft &&
                p.moverRect.left < finishLeft + (959 - 865) &&
                p.moverRect.top + pacHeight <= finishBottom &&
                newY + pacHeight > finishBottom) {
                hitBoundary = true;
            }

            bool inStartBox =
                (p.moverRect.left + pacWidth > startLeft &&
                 p.moverRect.left < startRight &&
                 p.moverRect.top + pacHeight > (startBottom - (394 - 254)) &&
                 p.moverRect.top < startBottom);

            bool inFinishBox =
                (p.moverRect.left + pacWidth > finishLeft &&
                 p.moverRect.left < finishLeft + (959 - 865) &&
                 p.moverRect.top + pacHeight > (finishBottom - (394 - 254)) &&
                 p.moverRect.top < finishBottom);

            bool inPlayAreaHoriz =
                (p.moverRect.left + pacWidth > playLeft &&
                 p.moverRect.left < 844);

            if (!inStartBox && !inFinishBox && inPlayAreaHoriz &&
                newY + pacHeight > playBottom) {
                hitBoundary = true;
            }
        }

        if (!hitBoundary)
            p.moverRect.top = newY;
    }


    else if (key == sf::Keyboard::Right) {

        newX += 4;
        bool hitBoundary = false;

        if (currentLevel == 1) {
            if (((newY > 113 && newY < 214) && (newX > 360)) || 
                ((newY > 214 && newY < 506) && (newX > 900))) {
                hitBoundary = true;
            }
        } 
        else if (currentLevel == 2) {

            if (newX + p.moverRect.width > 1005) {
                hitBoundary = true;
            }

            if (p.moverRect.left < 319 && newX + p.moverRect.width > 319) {
                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 430;
                int openingBottom = 482;

                if (pacBottom <= openingTop || pacTop >= openingBottom) {
                    hitBoundary = true;
                }
            }

            if (p.moverRect.top >= 149 && p.moverRect.top + p.moverRect.height <= 502 && 
                p.moverRect.left < 844 && newX + p.moverRect.width > 844) {

                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;

                bool overlapsOpening = !(pacBottom <= openingTop || pacTop >= openingBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }

            if (p.moverRect.left < 865 && newX + p.moverRect.width >= 865) {

                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;

                bool overlapsOpening = !(pacBottom <= openingTop || pacTop >= openingBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }
        } 
        else if (currentLevel == 3) {

            int pacTop    = p.moverRect.top;
            int pacBottom = p.moverRect.top + p.moverRect.height;
            int pacWidth  = p.moverRect.width;

            int startBoxRightWallX = 324;
            int startOpeningTop    = 304;
            int startOpeningBottom = 350;

            if (p.moverRect.left + pacWidth <= startBoxRightWallX &&
                p.moverRect.left >= 215 &&
                pacTop >= 254 && pacBottom <= 394 &&
                newX + pacWidth > startBoxRightWallX) {

                bool overlapsOpening =
                    !(pacBottom <= startOpeningTop || pacTop >= startOpeningBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }

            int finishWallX        = 854;
            int finishOpeningTop   = 304;
            int finishOpeningBottom= 350;

            if (p.moverRect.left + pacWidth <= finishWallX &&
                newX + pacWidth > finishWallX) {

                bool overlapsOpening =
                    !(pacBottom <= finishOpeningTop || pacTop >= finishOpeningBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }

            int playRight = 844;

            if (p.moverRect.left < playRight &&
                newX + pacWidth > playRight) {

                int openingTop    = 304;
                int openingBottom = 350;

                bool overlapsOpening =
                    !(pacBottom <= openingTop || pacTop >= openingBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }
        }

        if (!hitBoundary)
            p.moverRect.left = newX;
    }


    else if (key == sf::Keyboard::Left) {

        newX -= 4;
        bool hitBoundary = false;

        if (currentLevel == 1) {
            if (((newY > 113 && newY < 404) && (newX < 258)) || 
                ((newY > 404 && newY < 506) && (newX < 799))) {
                hitBoundary = true;
            }
        } 
        else if (currentLevel == 2) {

            if (newX < 171) {
                hitBoundary = true;
            }

            if (p.moverRect.top >= 149 && p.moverRect.top + p.moverRect.height <= 502 && 
                p.moverRect.left > 334 && newX < 334) {
                hitBoundary = true;
            }

            if (p.moverRect.left < 865 && newX >= 865) {

                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;

                if (pacBottom <= openingTop || pacTop >= openingBottom) {
                    hitBoundary = true;
                }
            } 
            else if (p.moverRect.left >= 865 && newX < 865) {

                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;

                if (pacBottom <= openingTop || pacTop >= openingBottom) {
                    hitBoundary = true;
                }
            }
        } 
        else if (currentLevel == 3) {

            int pacTop    = p.moverRect.top;
            int pacBottom = p.moverRect.top + p.moverRect.height;
            int pacWidth  = p.moverRect.width;

            int startLeft   = 215;
            int startRight  = 319;
            int startTop    = 254;
            int startBottom = 394;

            if (p.moverRect.left >= startLeft &&
                p.moverRect.left < startRight &&
                pacTop >= startTop && pacBottom <= startBottom &&
                newX < startLeft) {
                hitBoundary = true;
            }

            int finishLeft   = 865;
            int finishRight  = 959;
            int finishTop    = 254;
            int finishBottom = 394;

            if (p.moverRect.left >= finishLeft &&
                p.moverRect.left < finishRight &&
                pacTop >= finishTop && pacBottom <= finishBottom &&
                newX < finishLeft) {
                hitBoundary = true;
            }

            int playLeft = 334;

            if (p.moverRect.left > playLeft &&
                newX < playLeft) {

                int openingTop    = 304;
                int openingBottom = 350;

                bool overlapsOpening =
                    !(pacBottom <= openingTop || pacTop >= openingBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }
        }

        if (!hitBoundary)
            p.moverRect.left = newX;
    }
}



// =====================================================
//    DRAWING + RESET FUNCTIONS (unchanged)
// =====================================================

void Pacman::freezepacman(sf::Keyboard::Key key)
{
    // Do nothing – Pac-Man remains frozen
}

void Pacman::drawPacman(sf::RenderWindow* window, sf::Texture* assets)
{
    if(assets != nullptr)
    {
        sf::Sprite sprite;
        sprite.setTexture(*assets);
        sprite.setTextureRect(p.srcRect);
        sprite.setPosition(p.moverRect.left, p.moverRect.top);
        window->draw(sprite);
    }
}

Unit& Pacman::pacgetter() {
    return p;
}

Unit& Pacman::pacresetter(Unit& p2) {
    p2 = {{305,174,37,40}, {315, 180, 30, 30}};
    return p2;
}

void Pacman::resetLevel2()
{
    int startBoxLeft = 171;
    int startBoxTop = 148;
    int startBoxRight = 319;
    int startBoxBottom = 469;
    int pacmanWidth = 30;
    int pacmanHeight = 30;
    
    int randomX = startBoxLeft + (rand() % (startBoxRight - startBoxLeft - pacmanWidth + 1));
    int randomY = startBoxTop + (rand() % (startBoxBottom - startBoxTop - pacmanHeight + 1));
    
    p = {{305,174,37,40}, {randomX, randomY, pacmanWidth, pacmanHeight}};
}

void Pacman::resetLevel3()
{
    int startBoxLeft = 215;
    int startBoxTop = 254;
    int startBoxRight = 319;
    int startBoxBottom = 394;
    int pacmanWidth = 30;
    int pacmanHeight = 30;

    int randomX = startBoxLeft + (rand() % (startBoxRight - startBoxLeft - pacmanWidth + 1));
    int randomY = startBoxTop + (rand() % (startBoxBottom - startBoxTop - pacmanHeight + 1));

    p = {{305,174,37,40}, {randomX, randomY, pacmanWidth, pacmanHeight}};
}

void Pacman::setLevel(int level)
{
    currentLevel = level;
}
