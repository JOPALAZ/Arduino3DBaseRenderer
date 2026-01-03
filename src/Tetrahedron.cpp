#include "Tetrahedron.h"

Tetrahedron::Tetrahedron(int16_t size, Vector3i center)
:Shape3D(_p, _pb, _v,(uint8_t)4,_e,(uint8_t)6,center)
{
    // Define 4 vertices for a regular tetrahedron
    // Vertex 0: Top
    points[0] = {center.x, (int16_t)(center.y - size), center.z};
    // Vertex 1: Bottom Left Front
    points[1] = {(int16_t)(center.x - size), (int16_t)(center.y + size), (int16_t)(center.z + size)};
    // Vertex 2: Bottom Right Front
    points[2] = {(int16_t)(center.x + size), (int16_t)(center.y + size), (int16_t)(center.z + size)};
    // Vertex 3: Bottom Center Back
    points[3] = {center.x, (int16_t)(center.y + size), (int16_t)(center.z - size)};
}
