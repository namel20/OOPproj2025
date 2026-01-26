#include "orange.hpp"
#include <cstdlib>
#include <algorithm>

Orange::Orange()
    : Enemy(
        sf::IntRect{353, 250, 41, 34}, // orange src rect
        sf::IntRect{265, 302, 30, 30}, // level 1 start
        Axis::Horizontal,
        /*level1Min*/ 265,
        /*level1Max*/ 893,
        /*speed*/ 2)
{
    moverRect.width = 20;
    moverRect.height = 20;
}

void Orange::resetLevel1()
{
    // Level 1 starting position for Orange enemy
    moverRect.left = 265;
    moverRect.top  = 302;
    level1Tracker.srcRect = {353,250,41,34};
    level1Tracker.moverRect = {265, 302, 30, 30}; // Reset tracker unit
    movingPositive = true; // start moving right
}

void Orange::resetLevel2()
{
    movingPositive = true;

    int margin = 200;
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

void Orange::setLevel2Position(int x, int y)
{
    moverRect.left = x;
    moverRect.top = y;
    movingPositive = true; // Initialize direction
}

void Orange::resetLevel3() {
    resetLevel2();  // Same as Level 2
}