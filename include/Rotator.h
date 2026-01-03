#pragma once
#include <avr/pgmspace.h>
#include "Vector2u.h"
#include "Vector2i.h"
#include "Vector3i.h"

/** * Sine Look-Up Table: 256 values representing a full circle (0-255).
 * Amplitude is 256 (where 256 represents 1.0).
 * Stored in PROGMEM to save RAM.
 */
const int16_t SIN_TAB[256] PROGMEM = {
    0, 6, 12, 18, 25, 31, 37, 43, 49, 56, 62, 68, 74, 80, 86, 92, 97, 103, 109, 115, 120, 126, 131, 136, 142, 147, 152, 157, 162, 167, 171, 176, 180, 185, 189, 193, 197, 201, 205, 208, 212, 215, 219, 222, 225, 228, 231, 233, 236, 238, 240, 242, 244, 246, 247, 249, 250, 251, 252, 253, 254, 254, 255, 255, 255, 255, 255, 254, 254, 253, 252, 251, 250, 249, 247, 246, 244, 242, 240, 238, 236, 233, 231, 228, 225, 222, 219, 215, 212, 208, 205, 201, 197, 193, 189, 185, 180, 176, 171, 167, 162, 157, 152, 147, 142, 136, 131, 126, 120, 115, 109, 103, 97, 92, 86, 80, 74, 68, 62, 56, 49, 43, 37, 31, 25, 18, 12, 6, 0, -6, -12, -18, -25, -31, -37, -43, -49, -56, -62, -68, -74, -80, -86, -92, -97, -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176, -180, -185, -189, -193, -197, -201, -205, -208, -212, -215, -219, -222, -225, -228, -231, -233, -236, -238, -240, -242, -244, -246, -247, -249, -250, -251, -252, -253, -254, -254, -255, -255, -255, -255, -255, -254, -254, -253, -252, -251, -250, -249, -247, -246, -244, -242, -240, -238, -236, -233, -231, -228, -225, -222, -219, -215, -212, -208, -205, -201, -197, -193, -189, -185, -180, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103, -97, -92, -86, -80, -74, -68, -62, -56, -49, -43, -37, -31, -25, -18, -12, -6
};

// Macros to fetch Sin/Cos values. Cosine is Sine offset by 90 degrees (64 steps in 256 scale).
#define _GET_SIN(a) (int16_t)pgm_read_word(&SIN_TAB[(uint8_t)(a)])
#define _GET_COS(a) (int16_t)pgm_read_word(&SIN_TAB[(uint8_t)((a) + 64)])

class Rotator
{
public:
    /**
     * @brief Rotates a 2D point around a center using 8-bit fixed-point math.
     * @param angle Rotation angle from 0 to 255 (where 256 = 360 degrees).
     * @param direction true for Clockwise, false for Counter-Clockwise.
     */
    static Vector2i rotateAround(Vector2i point, Vector2i center, uint8_t angle, bool direction);
    /**
     * @brief Rotates a 3D point around a center using XYZ Euler order.
     * @param angles Vector3i containing 8-bit angles (0-255).
     */
    template<typename Vec3>
    static Vector3i rotateVec3Around(Vec3 point, Vector3i center, Vector3i angles)
    {
        // 1. Move point relative to center
        int32_t x = point.x - center.x;
        int32_t y = point.y - center.y;
        int32_t z = point.z - center.z;

        // 2. Rotation around X axis (affects Y and Z)
        if (angles.x != 0) {
            int16_t s = _GET_SIN(angles.x);
            int16_t c = _GET_COS(angles.x);
            int32_t oldY = y;
            y = (oldY * c - z * s) >> 8;
            z = (oldY * s + z * c) >> 8;
        }

        // 3. Rotation around Y axis (affects X and Z)
        if (angles.y != 0) {
            int16_t s = _GET_SIN(angles.y);
            int16_t c = _GET_COS(angles.y);
            int32_t oldX = x;
            x = (oldX * c + z * s) >> 8;
            z = (-oldX * s + z * c) >> 8;
        }

        // 4. Rotation around Z axis (affects X and Y)
        if (angles.z != 0) {
            int16_t s = _GET_SIN(angles.z);
            int16_t c = _GET_COS(angles.z);
            int32_t oldX = x;
            x = (oldX * c - y * s) >> 8;
            y = (oldX * s + y * c) >> 8;
        }

        // 5. Shift back to world coordinates
        return { (int16_t)(x + center.x), (int16_t)(y + center.y), (int16_t)(z + center.z) };
    }

    /**
     * @brief Helper for Vector2u to Vector2u rotation.
     */
    static Vector2u rotate2uAround(Vector2u point, Vector2u center, uint8_t angle, bool direction);

    /**
     * @brief Helper for Vector2u to Vector2i rotation.
     */
    static Vector2i rotate2iAround(Vector2u point, Vector2u center, uint8_t angle, bool direction);
};