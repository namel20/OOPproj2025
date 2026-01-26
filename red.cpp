#include "red.hpp"
#include <cstdlib>
#include <algorithm>

Red::Red()
    : Enemy(
        // srcRect: where the red ghost sprite is on the sprite sheet
        sf::IntRect{596, 250, 40, 37},
        // initial moverRect (level 1 start position)
        sf::IntRect{265, 228, 30, 30},
        Axis::Horizontal,
        /*level1Min*/ 265,
        /*level1Max*/ 893,
        /*speed*/ 2)
{
    moverRect.width = 20;
    moverRect.height = 20;
}

void Red::resetLevel1()
{
    // Level 1 starting position for Red enemy
    moverRect.left = 265;
    moverRect.top  = 228;
    level1Tracker.srcRect = {596,250,40,37};
    level1Tracker.moverRect = {265, 228, 30, 30}; // Reset tracker unit
    movingPositive = true; // start moving right
}

void Red::resetLevel2()
{
    movingPositive = true; // start moving right

    int margin = 50;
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

void Red::setLevel2Position(int x, int y)
{
    moverRect.left = x;
    moverRect.top = y;
    movingPositive = true; // Initialize direction
}
void Red::resetLevel3() {
    resetLevel2();  // Same as Level 2
}