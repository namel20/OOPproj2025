#include "pacman.hpp"
#include<iostream>
#include <cstdlib>
#include <ctime>

// Static member initialization
int Pacman::currentLevel = 1; // Default to Level 1

void Pacman::setLevel(int level)
{
    currentLevel = level;
}


// void Pacman::movePacman(sf::Keyboard::Key key) {
//     if (key == sf::Keyboard::Up) {

//         if (((p.moverRect.left > 247 && p.moverRect.left < 398) && (p.moverRect.top < 124))||((p.moverRect.left > 360 && p.moverRect.left < 930) && (p.moverRect.top < 225))) {
            
//         }
//         else {
//             p.moverRect.top -= 4;
//         }    

//     } 
//     else if (key == sf::Keyboard::Down) {

//         if (((p.moverRect.left > 247 && p.moverRect.left < 788) && (p.moverRect.top > 372)) || ((p.moverRect.left > 788 && p.moverRect.left < 930) && (p.moverRect.top > 474))) {

//         }
//         else {
//             p.moverRect.top += 4;
//         }
        
//     } else if (key == sf::Keyboard::Right) {
//         if ((p.moverRect.top > 113 && p.moverRect.top < 214) && (p.moverRect.left > 360) || (p.moverRect.top > 214 && p.moverRect.top < 506) && (p.moverRect.left > 900)) {
            
//         }
//         else {
//             p.moverRect.left += 4;
//         }
        
//     } else if (key == sf::Keyboard::Left) {
//         if ((p.moverRect.top > 113 && p.moverRect.top < 404) && (p.moverRect.left < 258) || (p.moverRect.top > 404 && p.moverRect.top < 506) && (p.moverRect.left < 799)) {
            
//         }
//         else {
//             p.moverRect.left -= 4;
//         }
        
//     }
// }

void Pacman::movePacman(sf::Keyboard::Key key) {
    // Store potential new position
    int newX = p.moverRect.left;
    int newY = p.moverRect.top;

    if (key == sf::Keyboard::Up) {
        newY -= 4;
        bool hitBoundary = false;
        
        if (currentLevel == 1) {
            // Level 1 boundaries (from commented code)
            if (((newX > 247 && newX < 398) && (newY < 124)) || 
                ((newX > 360 && newX < 930) && (newY < 225))) {
                hitBoundary = true;
            }
        } else if (currentLevel == 2) {
            // Level 2 boundaries - Up movement
            // Top boundary of entire game area
            if (newY < 148) {
                hitBoundary = true;
            }
            // Middle Play Area top boundary (y=149) - hard wall
            // Only block if in play area (between Start Box and Finish Box)
            if (newX >= 334 && newX + p.moverRect.width <= 844 && newY < 149) {
                hitBoundary = true;
            }
        } else if (currentLevel == 3) {
            // Level 3: enforce solid top walls for Start Box, Finish Box, and Middle Play Area
            int pacWidth  = p.moverRect.width;
            int pacHeight = p.moverRect.height;

            // Start Box: (215,254) to (319,394)
            int startLeft = 215;
            int startTop  = 254;
            int startRight = 319;

            // Finish Box: (865,254) to (959,394)
            int finishLeft = 865;
            int finishTop  = 254;

            // Middle Play Area: (334,149) to (844,502)
            int playLeft   = 334;
            int playTop    = 149;
            int playRight  = 844;

            // If Pac-Man is inside Start Box, prevent leaving through the top
            if (p.moverRect.left + pacWidth > startLeft &&
                p.moverRect.left < startRight &&
                p.moverRect.top >= startTop &&
                newY < startTop) {
                hitBoundary = true;
            }

            // If Pac-Man is inside Finish Box, prevent leaving through the top
            if (p.moverRect.left + pacWidth > finishLeft &&
                p.moverRect.left < finishLeft + pacWidth &&
                p.moverRect.top >= finishTop &&
                newY < finishTop) {
                hitBoundary = true;
            }

            // If Pac-Man is in the middle play area (not in a box), he cannot cross the top boundary (y = 149)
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
        
        if (hitBoundary) {
            return; // Don't move - hit boundary
        } else {
            p.moverRect.top = newY;
        }    

    } 
    else if (key == sf::Keyboard::Down) {
        newY += 4;
        bool hitBoundary = false;
        
        if (currentLevel == 1) {
            // Level 1 boundaries
            if (((newX > 247 && newX < 788) && (newY > 372)) || 
                ((newX > 788 && newX < 930) && (newY > 474))) {
                hitBoundary = true;
            }
        } else if (currentLevel == 2) {
            // Level 2 boundaries - Down movement
            // Bottom boundary of entire game area
            if (newY + p.moverRect.height > 510) {
                hitBoundary = true;
            }
            // Start Box bottom boundary (y=469) - but only if in Start Box area
            if (newX >= 171 && newX <= 319 && newY + p.moverRect.height > 469) {
                hitBoundary = true;
            }
            // Middle Play Area bottom boundary (y=502) - hard wall
            // Only block if in play area (between Start Box and Finish Box)
            if (newX >= 334 && newX + p.moverRect.width <= 844 && newY + p.moverRect.height > 502) {
                hitBoundary = true;
            }
        } else if (currentLevel == 3) {
            // Level 3: enforce solid bottom walls for Start Box, Finish Box, and Middle Play Area
            int pacWidth  = p.moverRect.width;
            int pacHeight = p.moverRect.height;

            // Start Box: (215,254) to (319,394)
            int startLeft   = 215;
            int startBottom = 394;
            int startRight  = 319;

            // Finish Box: (865,254) to (959,394)
            int finishLeft   = 865;
            int finishBottom = 394;

            // Middle Play Area: (334,149) to (844,502)
            int playLeft   = 334;
            int playBottom = 502;

            // If Pac-Man is inside Start Box, prevent leaving through the bottom
            if (p.moverRect.left + pacWidth > startLeft &&
                p.moverRect.left < startRight &&
                p.moverRect.top + pacHeight <= startBottom &&
                newY + pacHeight > startBottom) {
                hitBoundary = true;
            }

            // If Pac-Man is inside Finish Box, prevent leaving through the bottom
            if (p.moverRect.left + pacWidth > finishLeft &&
                p.moverRect.left < finishLeft + (959 - 865) &&
                p.moverRect.top + pacHeight <= finishBottom &&
                newY + pacHeight > finishBottom) {
                hitBoundary = true;
            }

            // If Pac-Man is in the middle play area (not in a box), he cannot cross the bottom boundary (y = 502)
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
        
        if (hitBoundary) {
            return; // Don't move - hit boundary
        } else {
            p.moverRect.top = newY;
        }
        
    } else if (key == sf::Keyboard::Right) {
        newX += 4;
        bool hitBoundary = false;
        
        if (currentLevel == 1) {
            // Level 1 boundaries
            if (((newY > 113 && newY < 214) && (newX > 360)) || 
                ((newY > 214 && newY < 506) && (newX > 900))) {
                hitBoundary = true;
            }
        } else if (currentLevel == 2) {
            // Level 2 boundaries - Right movement
            // Right boundary of entire game area (Finish Box right edge)
            if (newX + p.moverRect.width > 1005) {
                hitBoundary = true;
            }
            // Start Box right boundary - solid wall except for opening
            // Opening: x=319, y from 430 to 482 (moved down from 417-469)
            // Solid wall: x=319, y from 151 to 430 and 482 to 469
            // Check if we're currently in Start Box and trying to exit right
            if (p.moverRect.left < 319 && newX + p.moverRect.width > 319) {
                // Check if we're trying to pass through the opening
                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 430;  // Moved down
                int openingBottom = 482; // Moved down
                
                // If Pac-Man's vertical position doesn't overlap with opening, block movement
                if (pacBottom <= openingTop || pacTop >= openingBottom) {
                    hitBoundary = true;
                }
            }
            // Middle Play Area right boundary (x=844) - hard wall
            // Only block if in play area vertically
            // Allow passage if going to Finish Box opening
            if (p.moverRect.top >= 149 && p.moverRect.top + p.moverRect.height <= 502 && 
                p.moverRect.left < 844 && newX + p.moverRect.width > 844) {
                // Check if we're trying to enter Finish Box through opening
                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;
                bool overlapsOpening = !(pacBottom <= openingTop || pacTop >= openingBottom);
                
                // Only block if NOT going through the opening (i.e., not aligned with opening)
                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }
            // Finish Box left boundary - check when entering from play area
            // Opening: x=865, y from 148 to 180
            // Check if we're entering Finish Box from play area (crossing x=865)
            if (p.moverRect.left < 865 && newX + p.moverRect.width >= 865) {
                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;
                
                // Check if Pac-Man overlaps with the opening vertically
                bool overlapsOpening = !(pacBottom <= openingTop || pacTop >= openingBottom);
                
                // If Pac-Man's vertical position doesn't overlap with opening, block movement
                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }
        } else if (currentLevel == 3) {
            // Level 3: handle Start Box right wall (with opening),
            // Finish Box left wall (with opening), and Middle Play Area right boundary
            int pacTop    = p.moverRect.top;
            int pacBottom = p.moverRect.top + p.moverRect.height;
            int pacWidth  = p.moverRect.width;

            // --- Start Box right wall ---
            // Start Box: (215,254) to (319,394)
            // Opening on right side: x = 324, y from 304 to 350
            int startBoxRightWallX = 324;
            int startOpeningTop    = 304;
            int startOpeningBottom = 350;

            // If crossing the Start Box right wall from inside to outside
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

            // --- Finish Box left wall ---
            // Finish Box: (865,254) to (959,394)
            // Opening on left side: x = 854, y from 304 to 350
            int finishWallX        = 854;
            int finishOpeningTop   = 304;
            int finishOpeningBottom= 350;

            // Entering Finish Box from the left must go through opening only
            if (p.moverRect.left + pacWidth <= finishWallX &&
                newX + pacWidth > finishWallX) {

                bool overlapsOpening =
                    !(pacBottom <= finishOpeningTop || pacTop >= finishOpeningBottom);

                if (!overlapsOpening) {
                    hitBoundary = true;
                }
            }

            // --- Middle Play Area right boundary ---
            // Middle Play Area: (334,149) to (844,502)
            int playRight = 844;

            // If in the play area and trying to cross x = 844, allow only
            // when aligned with the Finish Box opening band (y 304..350)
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
        
        if (hitBoundary) {
            return; // Don't move - hit boundary
        } else {
            p.moverRect.left = newX;
        }
        
    } else if (key == sf::Keyboard::Left) {
        newX -= 4;
        bool hitBoundary = false;
        
        if (currentLevel == 1) {
            // Level 1 boundaries
            if (((newY > 113 && newY < 404) && (newX < 258)) || 
                ((newY > 404 && newY < 506) && (newX < 799))) {
                hitBoundary = true;
            }
        } else if (currentLevel == 2) {
            // Level 2 boundaries - Left movement
            // Left boundary of entire game area (Start Box left edge)
            if (newX < 171) {
                hitBoundary = true;
            }
            // Middle Play Area left boundary (x=334) - hard wall
            // Only block if in play area vertically
            if (p.moverRect.top >= 149 && p.moverRect.top + p.moverRect.height <= 502 && 
                p.moverRect.left > 334 && newX < 334) {
                hitBoundary = true;
            }
            // Finish Box left boundary - solid wall except for opening
            // Opening: x=865, y from 148 to 180
            // Solid wall: x=865, y from 180 to 510
            // Check if we're crossing the Finish Box left boundary (x=865)
            if (p.moverRect.left < 865 && newX >= 865) {
                // Entering Finish Box from play area - check opening
                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;
                
                // If Pac-Man's vertical position doesn't overlap with opening, block movement
                if (pacBottom <= openingTop || pacTop >= openingBottom) {
                    hitBoundary = true;
                }
            } else if (p.moverRect.left >= 865 && newX < 865) {
                // Exiting Finish Box - also check opening
                int pacTop = p.moverRect.top;
                int pacBottom = p.moverRect.top + p.moverRect.height;
                int openingTop = 148;
                int openingBottom = 180;
                
                // If Pac-Man's vertical position doesn't overlap with opening, block movement
                if (pacBottom <= openingTop || pacTop >= openingBottom) {
                    hitBoundary = true;
                }
            }
        } else if (currentLevel == 3) {
            // Level 3: block solid sides of Start/Finish boxes for left movement
            // and enforce Middle Play Area left boundary, with only the Start Box opening as a passage
            int pacTop    = p.moverRect.top;
            int pacBottom = p.moverRect.top + p.moverRect.height;
            int pacWidth  = p.moverRect.width;

            // Start Box: (215,254) to (319,394)
            int startLeft   = 215;
            int startRight  = 319;
            int startTop    = 254;
            int startBottom = 394;

            // If inside Start Box, prevent crossing left wall
            if (p.moverRect.left >= startLeft &&
                p.moverRect.left < startRight &&
                pacTop >= startTop && pacBottom <= startBottom &&
                newX < startLeft) {
                hitBoundary = true;
            }

            // Finish Box: (865,254) to (959,394)
            int finishLeft   = 865;
            int finishRight  = 959;
            int finishTop    = 254;
            int finishBottom = 394;

            // If inside Finish Box, prevent crossing left wall (cannot exit through solid wall)
            if (p.moverRect.left >= finishLeft &&
                p.moverRect.left < finishRight &&
                pacTop >= finishTop && pacBottom <= finishBottom &&
                newX < finishLeft) {
                hitBoundary = true;
            }

            // --- Middle Play Area left boundary ---
            // Middle Play Area: (334,149) to (844,502)
            int playLeft = 334;

            // Pac-Man cannot cross x = 334 from right to left, except where aligned
            // with the Start Box opening band (y 304..350)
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
        
        if (hitBoundary) {
            return; // Don't move - hit boundary
        } else {
            p.moverRect.left = newX;
        }
    }
}

void Pacman:: freezepacman(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Up) 
    {   

    } 
    else if (key == sf::Keyboard::Down) 
    {
        
    } 
    else if (key == sf::Keyboard::Right) 
    {
    
        
    } 
    
    else if (key == sf::Keyboard::Left) 
    {
        
    }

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

Unit& Pacman::pacresetter( Unit& p ) {
    p = {{305,174,37,40}, {315, 180, 30, 30}};
    return p;
}

void Pacman::resetLevel2()
{
    // Level 2 starting position for Pacman - random spawn in Start Box
    // Start Box: (171,148) to (319,469)
    // Opening is at right side: x=319, y from 417 to 469
    // Pac-Man size: 30x30, so we need to account for that
    int startBoxLeft = 171;
    int startBoxTop = 148;
    int startBoxRight = 319;
    int startBoxBottom = 469;
    int pacmanWidth = 30;
    int pacmanHeight = 30;
    
    // Random position within Start Box bounds
    int randomX = startBoxLeft + (rand() % (startBoxRight - startBoxLeft - pacmanWidth + 1));
    int randomY = startBoxTop + (rand() % (startBoxBottom - startBoxTop - pacmanHeight + 1));
    
    p = {{305,174,37,40}, {randomX, randomY, pacmanWidth, pacmanHeight}};
}

// Level 3 starting position for Pacman - random spawn in Level 3 Start Box
// Start Box: (215,254) to (319,394)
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
