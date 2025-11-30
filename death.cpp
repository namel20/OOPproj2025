#include "death.hpp"
#include <iostream>
#include "game.hpp"

Death::Death()
{
    value=0;
}

void Death::operator ++()
{
    ++value;
}

void Death::display()
{
    std::cout<<value<<std::endl;
}

int Death::valueget()
{
    return value;
}

void Death::reset()
{
    value = 0;
}
