#include "pink.hpp"
#include <cstdlib>
#include <algorithm>

Pink::Pink()
    : Enemy(
        sf::IntRect{439, 250, 39, 37}, // pink src rect
        sf::IntRect{701, 232, 30, 30}, // level 1 start
        Axis::Vertical,
        /*level1Min*/ 232,
        /*level1Max*/ 376,
        /*speed*/ 2)
{
    moverRect.width = 20;
    moverRect.height = 20;
}

void Pink::resetLevel1()
{
    // Level 1 starting position for Pink enemy
    moverRect.left = 701;
    moverRect.top  = 232;
    level1Tracker.srcRect = {439,250,39,37};
    level1Tracker.moverRect = {701, 232, 30, 30}; // Reset tracker unit
    movingPositive = true; // start moving down
}

void Pink::resetLevel2()
{
    movingPositive = true; // start moving down

    int margin = 50; // you can tweak this to match old behavior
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

void Pink::setLevel2Position(int x, int y)
{
    moverRect.left = x;
    moverRect.top = y;
    movingPositive = true; // Initialize direction
}
void Pink::resetLevel3() {
    resetLevel2();  // Same as Level 2
}