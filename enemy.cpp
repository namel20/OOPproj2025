#include "enemy.hpp"
#include "pacman.hpp"
#include <algorithm>

Enemy::Enemy(const sf::IntRect& src,
             const sf::IntRect& mover,
             Axis axis,
             int level1Min,
             int level1Max,
             int speed)
    : axis(axis),
      level1Min(level1Min),
      level1Max(level1Max),
      speed(speed),
      movingPositive(true)
{
    srcRect   = src;
    moverRect = mover;
    // Initialize tracker to same position as main unit (Unit is aggregate, use brace initialization)
    level1Tracker.srcRect = src;
    level1Tracker.moverRect = mover;
}

void Enemy::drawEnemy(sf::RenderWindow* window, sf::Texture* assets)
{
    // draw sprite
    if (window && assets) {
        sf::Sprite sprite;
        sprite.setTexture(*assets);
        sprite.setTextureRect(srcRect);
        sprite.setPosition(static_cast<float>(moverRect.left),
                           static_cast<float>(moverRect.top));
        window->draw(sprite);
    }

    // move based on current level
    int level = Pacman::getLevel();
    if (level == 1) {
        moveLevel1();
    } else if (level == 2 || level == 3) {
        // Levels 2 and 3 share the same middle play-area boundaries.
        // Ghosts bounce inside the rectangle and never cross it.
        moveLevel2();
    }
}

// Original Level 1 movement pattern - fully shared, preserves exact original behavior
void Enemy::moveLevel1()
{
    if (axis == Axis::Horizontal) {
        // Original pattern: use tracker to determine direction
        if (level1Tracker.moverRect.left >= level1Max)
        {
            moverRect.left -= speed;
            if (moverRect.left == level1Min)
            {
                level1Tracker.moverRect.left = level1Min;
            }
        }
        else if (level1Tracker.moverRect.left < level1Max + 1)
        {
            moverRect.left += speed;
            if (moverRect.left == level1Max)
            {
                level1Tracker.moverRect.left = level1Max;
            }
        }
    } else { // Vertical
        // Original pattern: use tracker to determine direction
        if (level1Tracker.moverRect.top >= level1Max)
        {
            moverRect.top -= speed;
            if (moverRect.top == level1Min)
            {
                level1Tracker.moverRect.top = level1Min;
            }
        }
        else if (level1Tracker.moverRect.top < level1Max + 1)
        {
            moverRect.top += speed;
            if (moverRect.top == level1Max)
            {
                level1Tracker.moverRect.top = level1Max;
            }
        }
    }
}

// generic bounce movement for level 2 inside middle play area
void Enemy::moveLevel2()
{
    if (axis == Axis::Horizontal) {
        int minX = playAreaLeft;
        int maxX = playAreaRight - moverRect.width;

        if (movingPositive)
            moverRect.left += speed;
        else
            moverRect.left -= speed;

        if (moverRect.left <= minX) {
            moverRect.left = minX;
            movingPositive = true; // go right
        }
        if (moverRect.left >= maxX) {
            moverRect.left = maxX;
            movingPositive = false; // go left
        }
    } else { // Vertical
        int minY = playAreaTop;
        int maxY = playAreaBottom - moverRect.height;

        if (movingPositive)
            moverRect.top += speed;
        else
            moverRect.top -= speed;

        if (moverRect.top <= minY) {
            moverRect.top = minY;
            movingPositive = true; // go down
        }
        if (moverRect.top >= maxY) {
            moverRect.top = maxY;
            movingPositive = false; // go up
        }
    }
}

void Enemy::setLevel2Position(int x, int y)
{
    moverRect.left = x;
    moverRect.top = y;
    movingPositive = true; // Initialize direction
}

