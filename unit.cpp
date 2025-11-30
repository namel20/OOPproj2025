#include "unit.hpp"

bool Unit::checkCollision(const Unit& other) const 
{
        // Check if two rectangles intersect
        return !(moverRect.left + moverRect.width < other.moverRect.left ||
                 other.moverRect.left + other.moverRect.width < moverRect.left ||
                 moverRect.top + moverRect.height < other.moverRect.top ||
                 other.moverRect.top + other.moverRect.height < moverRect.top);
}
