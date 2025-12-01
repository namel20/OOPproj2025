#include "dot.hpp"
#include<iostream>
#include <SFML/Graphics.hpp>
#include "pacman.hpp"

Dot::Dot() 
{
    initializeDots();
}

// void Dot::initializeDots() 
// {
//     // Initialize dot positions (all inside maze boundaries)
//     dots = 
//     {
//         {{394, 185, 18, 18}, {570, 275, 20, 20}},
//         {{394, 185, 18, 18}, {599, 275, 20, 20}},
//         {{394, 185, 18, 18}, {627, 275, 20, 20}},
//         {{394, 185, 18, 18}, {656, 275, 20, 20}},
//         {{394, 185, 18, 18}, {285, 345, 20, 20}},
//         {{394, 185, 18, 18}, {322, 345, 20, 20}},
//         {{394, 185, 18, 18}, {285, 379, 20, 20}},
//         {{394, 185, 18, 18}, {322, 379, 20, 20}},
//         {{394, 185, 18, 18}, {588, 359, 20, 20}},
//     };
// }

// int Dot::drawDot(sf::RenderWindow* window, sf::Texture* assets, Pacman& pac) 
// {
//     for (auto& dot : dots) {
//         if(assets != nullptr && dot.moverRect.width > 0 && dot.moverRect.height > 0)
//         {
//             sf::Sprite sprite;
//             sprite.setTexture(*assets);
//             sprite.setTextureRect(dot.srcRect);
//             sprite.setPosition(dot.moverRect.left, dot.moverRect.top);
//             window->draw(sprite);
//         }

//         if (pac.pacgetter().checkCollision(dot)) {
//             dot = {{0, 0, 0, 0}, {0, 0, 0, 0}};
//             score += 1;
//             std::cout << "Score is " << score << std::endl;
//         }

//         int x = 430;  // 860/2
//         int y = 300;  // 600/2
//         Game a;

//         if(flag!=true)
//         {
//             if (pac.pacgetter().moverRect.left > 788 && pac.pacgetter().moverRect.top > 420)
//                 if(score == 9)
//                 {
//                     flag=true;
//                     checkval=1;
//                     a.renderText(window, "Game Over. You won!", x, y);
//                 }
//         }

//         if(score==9 && flag==true)
//         {
//             a.renderText(window, "Game Over. You won!", x, y);
//         }
//     }
//     return 1;
// }
void Dot::initializeDots() 
{
    // Default to Level 1
    initializeLevel1Dots();
}

void Dot::initializeLevel1Dots()
{
    // Level 1 - 9 dots
    dots = 
    {
        {{394, 185, 18, 18}, {570, 275, 20, 20}},
        {{394, 185, 18, 18}, {599, 275, 20, 20}},
        {{394, 185, 18, 18}, {627, 275, 20, 20}},
        {{394, 185, 18, 18}, {656, 275, 20, 20}},
        {{394, 185, 18, 18}, {285, 345, 20, 20}},
        {{394, 185, 18, 18}, {322, 345, 20, 20}},
        {{394, 185, 18, 18}, {285, 379, 20, 20}},
        {{394, 185, 18, 18}, {322, 379, 20, 20}},
        {{394, 185, 18, 18}, {588, 359, 20, 20}},
    };
    score = 0; // Reset score when switching levels
    flag = false;
    checkval = 0;
}

void Dot::initializeLevel2Dots()
{
    // Level 2 - 15 dots organized in 3 groups
    // Middle Play Area: (334,149) to (844,502)
    // Dot size: 20x20
    int playAreaLeft = 334;
    int playAreaTop = 149;
    int playAreaRight = 844;
    int playAreaBottom = 502;
    int dotSize = 20;
    
    // 10 dots in top-right corner (moved from center)
    int topRightStartX = playAreaRight - 200; // Start 200px from right edge
    int topRightStartY = playAreaTop + 30;    // Start 30px from top
    
    // 5 dots in bottom-left corner
    int bottomLeftStartX = playAreaLeft + 30;  // Start 30px from left edge
    int bottomLeftStartY = playAreaBottom - 150; // Start 150px from bottom
    
    dots = 
    {
        // Group 1: 10 dots in top-right corner (5 original + 5 moved from center)
        {{394, 185, 18, 18}, {topRightStartX, topRightStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 40, topRightStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 80, topRightStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 120, topRightStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX, topRightStartY + 40, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 40, topRightStartY + 40, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 80, topRightStartY + 40, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 120, topRightStartY + 40, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 40, topRightStartY + 80, dotSize, dotSize}},
        {{394, 185, 18, 18}, {topRightStartX + 80, topRightStartY + 80, dotSize, dotSize}},
        
        // Group 2: 5 dots in bottom-left corner
        {{394, 185, 18, 18}, {bottomLeftStartX, bottomLeftStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {bottomLeftStartX + 40, bottomLeftStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {bottomLeftStartX + 80, bottomLeftStartY, dotSize, dotSize}},
        {{394, 185, 18, 18}, {bottomLeftStartX, bottomLeftStartY + 40, dotSize, dotSize}},
        {{394, 185, 18, 18}, {bottomLeftStartX + 40, bottomLeftStartY + 40, dotSize, dotSize}},
    };
    score = 0; // Reset score when switching levels
    flag = false;
    checkval = 0;
}

void Dot::initializeLevel3Dots()
{
    // Level 3 - 20 dots inside the middle play area
    // Middle Play Area: (334,149) to (844,502)
    int playAreaLeft = 334;
    int playAreaTop = 149;
    int playAreaRight = 844;
    int playAreaBottom = 502;
    int dotSize = 20;

    dots.clear();

    // Helper lambda to add a dot
    auto addDot = [&](int x, int y) {
        dots.push_back({{394, 185, 18, 18}, {x, y, dotSize, dotSize}});
    };

    // 5 dots that were in the CENTER are now relocated to the TOP-RIGHT corner
    // Place them near (but inside) the top-right of the play area
    int movedTrBaseX = playAreaRight - 120; // a bit further left than the existing TR cluster
    int movedTrBaseY = playAreaTop + 60;    // slightly lower than the top edge
    addDot(movedTrBaseX,      movedTrBaseY);
    addDot(movedTrBaseX + 40, movedTrBaseY);
    addDot(movedTrBaseX + 80, movedTrBaseY);
    addDot(movedTrBaseX + 20, movedTrBaseY + 40);
    addDot(movedTrBaseX + 60, movedTrBaseY + 40);

    // 5 dots in the TOP-RIGHT corner (well inside the corner)
    int trBaseX = playAreaRight - 80;  // leave margin from right boundary
    int trBaseY = playAreaTop + 40;    // leave margin from top boundary
    addDot(trBaseX - 40, trBaseY);
    addDot(trBaseX,      trBaseY);
    addDot(trBaseX - 20, trBaseY + 30);
    addDot(trBaseX + 20, trBaseY + 30);
    addDot(trBaseX,      trBaseY + 60);

    // 5 dots in the BOTTOM-LEFT corner
    int blBaseX = playAreaLeft + 40;   // margin from left boundary
    int blBaseY = playAreaBottom - 80; // margin from bottom boundary
    addDot(blBaseX,      blBaseY);
    addDot(blBaseX + 40, blBaseY);
    addDot(blBaseX - 20, blBaseY - 30);
    addDot(blBaseX + 20, blBaseY - 30);
    addDot(blBaseX,      blBaseY - 60);

    // 5 dots in the BOTTOM-RIGHT corner
    int brBaseX = playAreaRight - 80;  // margin from right boundary
    int brBaseY = playAreaBottom - 80; // margin from bottom boundary
    addDot(brBaseX - 40, brBaseY);
    addDot(brBaseX,      brBaseY);
    addDot(brBaseX - 20, brBaseY - 30);
    addDot(brBaseX + 20, brBaseY - 30);
    addDot(brBaseX,      brBaseY - 60);

    score = 0; // Reset score when switching levels
    flag = false;
    checkval = 0;
}

int Dot::drawDot(sf::RenderWindow* window, sf::Texture* assets, Pacman& pac) 
{
    for (auto& dot : dots) {
        if(assets != nullptr && dot.moverRect.width > 0 && dot.moverRect.height > 0)
        {
            sf::Sprite sprite;
            sprite.setTexture(*assets);
            sprite.setTextureRect(dot.srcRect);
            sprite.setPosition(dot.moverRect.left, dot.moverRect.top);
            window->draw(sprite);
        }

        if (pac.pacgetter().checkCollision(dot)) {
            dot = {{0, 0, 0, 0}, {0, 0, 0, 0}};
            score += 1;
            std::cout << "Score is " << score << std::endl;
        }

        int x = 430;
        int y = 300;
        Game a;

        // Win condition check
        bool winConditionMet = false;
        int requiredScore = 0;

        int level = Pacman::getLevel();
        int pacX = pac.pacgetter().moverRect.left;
        int pacY = pac.pacgetter().moverRect.top;
        int pacWidth = pac.pacgetter().moverRect.width;
        int pacHeight = pac.pacgetter().moverRect.height;

        if (level == 1) {
            // Level 1: 9 dots, reach bottom-right area
            requiredScore = 9;
            winConditionMet = (pacX > 788 && pacY > 420);
        } else if (level == 2) {
            // Level 2: 15 dots, Pac-Man must be inside Level 2 Finish Box
            requiredScore = 15;
            // Finish Box Level 2: (860,164) to (1005,510)
            int finishBoxLeft = 860;
            int finishBoxTop = 164;
            int finishBoxRight = 1005;
            int finishBoxBottom = 510;

            winConditionMet = (pacX >= finishBoxLeft && 
                               pacX + pacWidth <= finishBoxRight &&
                               pacY >= finishBoxTop && 
                               pacY + pacHeight <= finishBoxBottom);
        } else if (level == 3) {
            // Level 3: 20 dots, Pac-Man must be inside Level 3 Finish Box
            requiredScore = 20;
            // Finish Box Level 3: (865,254) to (959,394)
            int finishBoxLeft = 865;
            int finishBoxTop = 254;
            int finishBoxRight = 959;
            int finishBoxBottom = 394;

            winConditionMet = (pacX >= finishBoxLeft && 
                               pacX + pacWidth <= finishBoxRight &&
                               pacY >= finishBoxTop && 
                               pacY + pacHeight <= finishBoxBottom);
        }

        if(flag!=true)
        {
            if (requiredScore > 0 && winConditionMet && score == requiredScore)
            {
                flag=true;
                checkval=1;
                a.renderText(window, "Game Over. You won!", x, y);
            }
        }

        if(score == requiredScore && flag==true)
        {
            a.renderText(window, "Game Over. You won!", x, y);
        }
    }
    return 1;
}
int Dot:: scoregetter()
{
    return score;
}

int Dot :: checkvalgetter()
{
    return checkval;
}
