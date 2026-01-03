#pragma once
#include<Arduino.h>

class SerialGpuDriver
{
public:
    static const uint8_t sizeX = 40;
    static const uint8_t sizeY  = 40;  
    void DrawFrame();
    void Initialize();
    void SetPixel(int16_t x, int16_t y, uint8_t val);
    void Clear();
    bool IsDotOnScreen(int16_t x, int16_t y);

protected:
    static const uint8_t bufferSize = (sizeX*sizeY)/8; 
    uint8_t GetPixel(int16_t x, int16_t y);
    uint8_t FrameBuffer[bufferSize]; 
};