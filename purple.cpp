#include "purple.hpp"
#include <cstdlib>
#include <algorithm>

Purple::Purple()
    : Enemy(
        sf::IntRect{663, 249, 40, 38}, // purple src rect
        sf::IntRect{265, 375, 30, 30}, // level 1 start
        Axis::Horizontal,
        /*level1Min*/ 265,
        /*level1Max*/ 893,
        /*speed*/ 2)
{
    moverRect.width = 20;
    moverRect.height = 20;
}

void Purple::resetLevel1()
{
    // Level 1 starting position for Purple enemy
    moverRect.left = 265;
    moverRect.top  = 375;
    level1Tracker.srcRect = {596,250,40,37};
    level1Tracker.moverRect = {265, 375, 30, 30}; // Reset tracker unit (note: uses different srcRect like original)
    movingPositive = true;
}

void Purple::resetLevel2()
{
    movingPositive = true;

    int margin = 150;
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
void Purple::resetLevel3() {
    resetLevel2();  // Same as Level 2
}