#pragma once

#include "enemy.hpp"
#include <SFML/Graphics.hpp>

//Orange inherits from Enemy Class
class Orange : public Enemy 
{
public:
    Orange();
    virtual void resetLevel1() override;
    virtual void resetLevel2() override;
    virtual void setLevel2Position(int x, int y) override;

    // Backward compatibility getter
    Unit& Orangegetter() { return *this; }
};
