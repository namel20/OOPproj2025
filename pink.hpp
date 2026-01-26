#pragma once

#include "enemy.hpp"
#include <SFML/Graphics.hpp>

//Pink inherits from Enemy Class
class Pink : public Enemy 
{
public:
    Pink();
    virtual void resetLevel1() override;
    virtual void resetLevel2() override;
    virtual void setLevel2Position(int x, int y) override;
    //virtual void resetLevel3() ;
    virtual void resetLevel3() override;
    // Backward compatibility getter
    Unit& pinkgetter() { return *this; }
};
