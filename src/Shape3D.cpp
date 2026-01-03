#include "Shape3D.h"


Shape3D::Shape3D(Vector3i* p, Vector2i* pb, bool* v, uint8_t vCount, 
        const uint8_t (*e)[2], uint8_t eCount, Vector3i c) 
    : points(p), pointsBuffer(pb), visible(v), vertexCount(vCount), 
        edges(e), edgeCount(eCount), center(c) {}

void Shape3D::Rotate(Vector3i angle, Vector3i cameraPos, Vector3i cameraAngle) {
    for (uint8_t i = 0; i < vertexCount; ++i) {
        // 1. OBJECT ROTATION (World Space)
        // We apply Yaw (Y) first, then Pitch (X) to maintain FPS-like behavior
        Vector3i worldP = points[i];
        
        // Rotate around Y-axis (Horizontal)
        if (angle.y != 0) {
            worldP = Rotator::rotateVec3Around(worldP, center, {0, angle.y, 0});
        }
        // Rotate around X-axis (Vertical)
        if (angle.x != 0) {
            worldP = Rotator::rotateVec3Around(worldP, center, {angle.x, 0, 0});
        }

        // 2. TRANSLATION TO CAMERA SPACE
        // Move the world so the camera is at {0,0,0}
        int32_t relX = (int32_t)worldP.x - cameraPos.x;
        int32_t relY = (int32_t)worldP.y - cameraPos.y;
        int32_t relZ = (int32_t)worldP.z - cameraPos.z;

        // 3. CAMERA ROTATION (Inverse World Rotation)
        // To make the camera look around, we rotate the world in the opposite direction.
        // For FPS: First rotate around Global Y, then Local X.
        Vector3i camRot = {(int16_t)relX, (int16_t)relY, (int16_t)relZ};
        
        // Rotate world around camera Y (Yaw)
        if (cameraAngle.y != 0) {
            camRot = Rotator::rotateVec3Around(camRot, {0, 0, 0}, {0, (int16_t)-cameraAngle.y, 0});
        }
        // Rotate world around camera X (Pitch)
        if (cameraAngle.x != 0) {
            camRot = Rotator::rotateVec3Around(camRot, {0, 0, 0}, {(int16_t)-cameraAngle.x, 0, 0});
        }

        // 4. CLIPPING & PROJECTION
        // If the point is behind the camera or too close, don't draw it.
        if (camRot.z <= 10) { // Small epsilon to prevent division by zero
            visible[i] = false;
            continue;
        }

        visible[i] = true;
        // Standard perspective projection: (x * focal) / z
        pointsBuffer[i].x = (int16_t)(((int32_t)camRot.x * focal) / camRot.z);
        pointsBuffer[i].y = (int16_t)(((int32_t)camRot.y * focal) / camRot.z);
    }
}