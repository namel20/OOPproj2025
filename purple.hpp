#pragma once

#include "enemy.hpp"
#include <SFML/Graphics.hpp>

//Purple inherits from Enemy Class
class Purple : public Enemy 
{
public:
    Purple();
    virtual void resetLevel1() override;
    virtual void resetLevel2() override;
    //virtual void resetLevel3() ;

    virtual void resetLevel3() override;

    // Backward compatibility getter
    Unit& purplegetter() { return *this; }
};
