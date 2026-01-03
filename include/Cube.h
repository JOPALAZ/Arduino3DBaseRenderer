#pragma once
#include "Vector2u.h"
#include "Vector2i.h"
#include "Vector3i.h"
#include "Rotator.h"
#include "Shape3D.h"
class Cube : public Shape3D {
protected:
    Vector3i _p[8];
    Vector2i _pb[8];
    bool _v[8];
    // Define edges staticly for all cubes
    uint8_t _e[12][2] = {
        {0,1}, {1,2}, {2,3}, {3,0}, {4,5}, {5,6}, {6,7}, {7,4}, {0,4}, {1,5}, {2,6}, {3,7}
    };

public:
    Cube(int16_t size, Vector3i center);
};