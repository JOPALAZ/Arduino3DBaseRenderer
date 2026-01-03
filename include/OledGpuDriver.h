#pragma once
#include<Arduino.h>
#include<SPI.h>
class OledGpuDriver
{
public:
    static const uint8_t sizeX = 128;
    static const uint8_t sizeY = 64;  
    void DrawFrame();
    
    void Initialize();

    void SetPixel(int16_t x, int16_t y, uint8_t val);

    void Clear();

    bool IsDotOnScreen(int16_t x, int16_t y);

protected:
    const int OLED_DC = 9;
    const int OLED_CS = 10;
    const int OLED_RESET = 8;
    const int ERROR_LIGHT = 4;
    static const size_t bufferSize = (sizeX*sizeY)/8; 

    void sendCommand(uint8_t cmd);

    void sendData(uint8_t data);
    uint8_t FrameBuffer[bufferSize]; 
    
};