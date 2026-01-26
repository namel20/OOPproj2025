#pragma once

#include "enemy.hpp"
#include <SFML/Graphics.hpp>

//Blue inherits from Enemy Class
class Blue : public Enemy 
{
public:
    Blue();
    virtual void resetLevel1() override;
    virtual void resetLevel2() override;
    //virtual void resetLevel3() ;
virtual void resetLevel3() override;
    // Backward compatibility getter
    Unit& Bluegetter() { return *this; }
};
