#pragma once

#include "enemy.hpp"
#include <SFML/Graphics.hpp>

//Red inherits from Enemy Class
class Red : public Enemy 
{
public:
    Red();
    virtual void resetLevel1() override;
    virtual void resetLevel2() override;
    virtual void setLevel2Position(int x, int y) override;
    virtual void resetLevel3() override;


    // Backward compatibility getter
    Unit& redgetter() { return *this; }
};
