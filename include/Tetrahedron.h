#pragma once
#include "Vector2i.h"
#include "Vector3i.h"
#include "Rotator.h"
#include "Gpu.h"
#include "Shape3D.h"

class Tetrahedron : public Shape3D
{
protected:
    Vector3i _p[4];
    Vector2i _pb[4];
    bool _v[4];
    // Define edges staticly for all cubes
    uint8_t _e[6][2] = {
        {0, 1}, {0, 2}, {0, 3}, // Lines from top to base
        {1, 2}, {2, 3}, {3, 1}  // Lines forming the triangular base
    };
public:
    Tetrahedron(int16_t size, Vector3i center);
};