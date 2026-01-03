#pragma once
#include "Vector2u.h"
#include "Vector2i.h"
#include "Rotator.h"

//TODO INHERIT FROM Shape2D or Sprite class.
class Cube2d
{
public:
    Cube2d(uint8_t size, Vector2u center)
    {
        points[0].x = center.x - size;
        points[1].x = center.x + size;
        points[2].x = center.x + size;
        points[3].x = center.x - size;

        points[4].x = center.x - size * 2;
        points[5].x = center.x + size * 2;
        points[6].x = center.x + size * 2;
        points[7].x = center.x - size * 2;

        points[0].y = center.y + size;
        points[1].y = center.y + size;
        points[2].y = center.y - size;
        points[3].y = center.y - size;

        points[4].y = center.y + size * 2;
        points[5].y = center.y + size * 2;
        points[6].y = center.y - size * 2;
        points[7].y = center.y - size * 2;
        
        this->center = center;
    }

    Vector2i* Rotate(uint8_t angle, bool direction)
    {
        for(uint8_t i = 0; i < 8; ++i)
        {   
            pointsBuffer[i] = Rotator::rotate2iAround(points[i], center, angle, direction);
        }
        return pointsBuffer;
    }

protected:
    Vector2u points[8];
    Vector2i pointsBuffer[8];
    Vector2u center;
};