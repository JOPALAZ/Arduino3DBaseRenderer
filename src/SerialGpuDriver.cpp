#include"SerialGpuDriver.h"

void SerialGpuDriver::DrawFrame()
{
    // for (uint8_t i = 0; i < bufferSize; i++)
    // {
    //     Serial.print(FrameBuffer[i]);
    //     Serial.print('\t');
    // }
    // Serial.println();
    // return;
    for (uint8_t i = sizeY; i > 0; i--)
    {
        char buffer[sizeX];
        for (uint8_t j = 0; j < sizeX; j++)
        {
            buffer[j] = GetPixel(j,i - 1)? '1' : '0';
        }
        Serial.println(buffer);
    }
}

void SerialGpuDriver::Initialize()
{
    Clear();
}

void SerialGpuDriver::SetPixel(int16_t x, int16_t y, uint8_t val)
{
    if(x >= sizeX || x < 0 || y >= sizeY || y < 0)
    {
        Serial.println("OUT OF BOUNDS!!!!!");
        return;
    }

    uint16_t bitNeeded = x + sizeX*(sizeY - 1 -y);
    uint8_t bitShift = bitNeeded % 8;
    uint8_t neededCellId = bitNeeded/8;
        
    uint8_t neededCell = FrameBuffer[neededCellId];
    
    uint8_t bitOperator = static_cast<uint8_t>(0x1) << bitShift;

    if(val)
    {
        FrameBuffer[neededCellId] = neededCell | bitOperator;
    }
    else
    {
        FrameBuffer[neededCellId] = neededCell & !bitOperator;
    }

} 


void SerialGpuDriver::Clear()
{
    for (uint8_t i = 0; i < bufferSize; i++)
    {
        FrameBuffer[i] = 0x0;
    }
} 

bool SerialGpuDriver::IsDotOnScreen(int16_t x, int16_t y)
{
    return x < sizeX && x >= 0 && y < sizeY && y >= 0;
}

uint8_t SerialGpuDriver::GetPixel(int16_t x, int16_t y)
{
    // char stringBuffer[256];

    if(x >= sizeX || x < 0 || y >= sizeY || y < 0)
    {
        Serial.println("OUT OF BOUNDS!!!!!");
        return false;
    }

    uint16_t bitNeeded = x + sizeX*(sizeY - 1 -y);
    uint8_t bitShift = bitNeeded % 8;
    uint8_t neededCellId = bitNeeded/8;
        
    uint8_t neededCell = FrameBuffer[neededCellId];
    
    uint8_t bitOperator = static_cast<uint8_t>(0x1) << bitShift;

    // snprintf( stringBuffer, 256, "X: %u | Y: %u | Result byte: %u | Result bit %u | bitNeeded %u | bitShift %u | neededCellId %u", x, y, neededCell, neededCell & bitOperator, bitNeeded, bitShift, neededCellId);

    // Serial.println(stringBuffer);

    return neededCell & bitOperator;
} 