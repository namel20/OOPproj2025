#include "blue.hpp"
#include <cstdlib>
#include <algorithm>

Blue::Blue()
    : Enemy(
        sf::IntRect{519, 250, 41, 37}, // blue src rect
        sf::IntRect{400, 232, 30, 30}, // level 1 start
        Axis::Vertical,
        /*level1Min*/ 232,
        /*level1Max*/ 376,
        /*speed*/ 2)
{
    moverRect.width = 20;
    moverRect.height = 20;
}

void Blue::resetLevel1()
{
    // Level 1 starting position for Blue enemy
    moverRect.left = 400;
    moverRect.top  = 232;
    level1Tracker.srcRect = {519,250,41,37};
    level1Tracker.moverRect = {400, 232, 30, 30}; // Reset tracker unit
    movingPositive = true; // start moving down
}

void Blue::resetLevel2()
{
    movingPositive = true;

    int margin = 250; // more centered, like your description
    int ghostW = moverRect.width;
    int ghostH = moverRect.height;

    int minX = playAreaLeft + margin;
    int maxX = playAreaRight - margin - ghostW;
    int minY = playAreaTop + margin;
    int maxY = playAreaBottom - margin - ghostH;

    if (maxX < minX) maxX = minX;
    if (maxY < minY) maxY = minY;

    moverRect.left = minX + (std::rand() % std::max(1, maxX - minX + 1));
    moverRect.top  = minY + (std::rand() % std::max(1, maxY - minY + 1));
}

void Blue::resetLevel3() {
    resetLevel2();  // Same as Level 2
}