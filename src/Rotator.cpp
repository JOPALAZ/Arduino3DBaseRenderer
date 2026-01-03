#include"Rotator.h"

Vector2i Rotator::rotateAround(Vector2i point, Vector2i center, uint8_t angle, bool direction)
{
    if (angle == 0) return point;

    int32_t relX = point.x - center.x;
    int32_t relY = point.y - center.y;

    int16_t s = _GET_SIN(angle);
    int16_t c = _GET_COS(angle);

    if (!direction) s = -s;

    Vector2i result;
    // Result is normalized by shifting right by 8 bits (equivalent to dividing by 256)
    result.x = (int16_t)((relX * c - relY * s) >> 8) + center.x;
    result.y = (int16_t)((relX * s + relY * c) >> 8) + center.y;

    return result;
}

Vector2u Rotator::rotate2uAround(Vector2u point, Vector2u center, uint8_t angle, bool direction)
{
    Vector2i res = rotateAround({(int)point.x, (int)point.y}, {(int)center.x, (int)center.y}, angle, direction);
    return {(uint8_t)res.x, (uint8_t)res.y};
}

Vector2i Rotator::rotate2iAround(Vector2u point, Vector2u center, uint8_t angle, bool direction)
{
    return rotateAround({(int16_t)point.x, (int16_t)point.y}, {(int16_t)center.x, (int16_t)center.y}, angle, direction);
}