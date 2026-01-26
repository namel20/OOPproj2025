#pragma once

#include "unit.hpp"
#include <SFML/Graphics.hpp>

// Base class for all ghosts (Red, Blue, Pink, Orange, Purple)
class Enemy : public Unit {
public:
    enum class Axis { Horizontal, Vertical };

    Enemy(const sf::IntRect& src,
          const sf::IntRect& mover,
          Axis axis,
          int level1Min,
          int level1Max,
          int speed = 2);

    virtual ~Enemy() = default;

    // draw + move (polymorphic entry point used by the game loop)
    virtual void drawEnemy(sf::RenderWindow* window, sf::Texture* assets);

    // level-specific resets implemented by each ghost
    virtual void resetLevel1() = 0;
    virtual void resetLevel2() = 0;
    virtual void resetLevel3() = 0;
      //virtual void resetLevel3() { resetLevel2(); }  // DEFAULT IMPLEMENTATION

    // Set Level 2 position (for spacing logic in Level2.cpp)
    virtual void setLevel2Position(int x, int y);

    // access to Unit for collision etc. (returns reference to self)
    Unit& getUnit() { return *this; }

protected:
    Axis axis;           // horizontal (x) or vertical (y) movement
    int level1Min;       // min position for level 1 movement
    int level1Max;       // max position for level 1 movement
    int speed;           // pixels per frame
    bool movingPositive; // true: right/down, false: left/up
    Unit level1Tracker; // Secondary unit for Level 1 direction tracking (original pattern)

    // shared movement logic
    void moveLevel1(); // Now fully shared in base class - preserves original behavior
    void moveLevel2();

    // level-2 play area (same for all ghosts)
    static constexpr int playAreaLeft   = 334;
    static constexpr int playAreaRight  = 844;
    static constexpr int playAreaTop    = 149;
    static constexpr int playAreaBottom = 502;
};
