#pragma once
#include<Arduino.h>
#include"Vector2u.h"
#include"Vector2i.h"
#define norm(x) ((x)>0?(x):0)

template<typename TDriver>
class Gpu
{
protected: 
    TDriver gpuDriver;
public:

    void Initialize()
    {
        gpuDriver.Initialize();
    } 

    void DrawFrame()
    {
        gpuDriver.DrawFrame();
    }

    void SetPixel(int16_t x, int16_t y, uint8_t val)
    {
        gpuDriver.SetPixel(x, y, val);
    } 

    void DrawLine(Vector2u vec1, Vector2u vec2, uint8_t val)
    {
        DrawLine(vec1.x, vec1.y, vec2.x, vec2.y, val);
    }

    void DrawLine(Vector2i vec1, Vector2i vec2, uint8_t val)
    {
        DrawLine(norm(vec1.x), norm(vec1.y), norm(vec2.x), norm(vec2.y), val);
    }

    void DrawLine(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t val)
    {
        if(!gpuDriver.IsDotOnScreen(x1,y1) && !gpuDriver.IsDotOnScreen(x2,y2))
        {
            return;
        }

        int16_t dx = abs(x2 - x1);
        int16_t dy = -abs(y2 - y1);
        
        int16_t sx = (x1 < x2) ? 1 : -1;
        int16_t sy = (y1 < y2) ? 1 : -1;
        
        int16_t err = dx + dy;

        while (1) {
            SetPixel(x1, y1, val);

            if (x1 == x2 && y1 == y2) break;

            int16_t e2 = 2 * err;

            if (e2 >= dy) {
                err += dy;
                x1 += sx;
            }

            if (e2 <= dx) {
                err += dx;
                y1 += sy;
            }
        }
    }

    void Clear()
    {
        gpuDriver.Clear();
    } 
};