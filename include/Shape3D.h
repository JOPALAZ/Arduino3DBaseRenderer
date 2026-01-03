#pragma once
#include "Vector2i.h"
#include "Vector3i.h"
#include "Rotator.h"
#include "Gpu.h"

class Shape3D {
protected:
    Vector3i* points;          // Pointer to vertices array
    Vector2i* pointsBuffer;    // Pointer to projected 2D points
    bool* visible;             // Pointer to visibility flags
    uint8_t vertexCount;       // Number of vertices
    
    const uint8_t (*edges)[2]; // Pointer to edges array
    uint8_t edgeCount;         // Number of edges
    
    Vector3i center;
    int16_t focal = 40;

public:
    Shape3D(Vector3i* p, Vector2i* pb, bool* v, uint8_t vCount, 
            const uint8_t (*e)[2], uint8_t eCount, Vector3i c);

    void Rotate(Vector3i angle, Vector3i cameraPos, Vector3i cameraAngle);

    template<typename TDriver>
    void Draw(Gpu<TDriver>& gpu, Vector2i offset) {
        for (uint8_t i = 0; i < edgeCount; i++) {
            uint8_t idx1 = edges[i][0];
            uint8_t idx2 = edges[i][1];

            if (visible[idx1] && visible[idx2]) {
                gpu.DrawLine(pointsBuffer[idx1].x + offset.x, pointsBuffer[idx1].y + offset.y, 
                             pointsBuffer[idx2].x + offset.x, pointsBuffer[idx2].y + offset.y, 0x1);
            }
        }
    }
};