#include "Cube.h"

Cube::Cube(int16_t size, Vector3i center) 
    : Shape3D(_p, _pb, _v, 8, _e, 12, center) 
{
    _p[0] = {(int16_t)(center.x - size), (int16_t)(center.y + size), (int16_t)(center.z + size)};
    _p[1] = {(int16_t)(center.x + size), (int16_t)(center.y + size), (int16_t)(center.z + size)};
    _p[2] = {(int16_t)(center.x + size), (int16_t)(center.y - size), (int16_t)(center.z + size)};
    _p[3] = {(int16_t)(center.x - size), (int16_t)(center.y - size), (int16_t)(center.z + size)};
    _p[4] = {(int16_t)(center.x - size), (int16_t)(center.y + size), (int16_t)(center.z - size)};
    _p[5] = {(int16_t)(center.x + size), (int16_t)(center.y + size), (int16_t)(center.z - size)};
    _p[6] = {(int16_t)(center.x + size), (int16_t)(center.y - size), (int16_t)(center.z - size)};
    _p[7] = {(int16_t)(center.x - size), (int16_t)(center.y - size), (int16_t)(center.z - size)};
}
