#pragma once
#include "Vector2u.h"
#include "Vector2i.h"
#include "Rotator.h"

//TODO INHERIT FROM Shape2D or Sprite class.
class Rectangle
{
public:
    Rectangle(uint8_t size, Vector2u center)
    {
        points[0].x = center.x - size;
        points[1].x = center.x + size;
        points[2].x = center.x + size;
        points[3].x = center.x - size;

        points[0].y = center.y + size;
        points[1].y = center.y + size;
        points[2].y = center.y - size;
        points[3].y = center.y - size;

        this->center = center;
    }

    Vector2i* Rotate(uint8_t angle, bool direction)
    {
        for(uint8_t i = 0; i < 4; ++i)
        {   
            pointsBuffer[i] = Rotator::rotate2iAround(points[i], center, angle, direction);
        }
        return pointsBuffer;
    }

protected:
    Vector2u points[4];
    Vector2i pointsBuffer[4];
    Vector2u center;
};