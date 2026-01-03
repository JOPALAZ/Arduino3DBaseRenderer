#include"OledGpuDriver.h"

void OledGpuDriver::DrawFrame()
{
    // Define the "Window" where data will be written
    // 0x21: Column Address Command
    sendCommand(0x21); 
    sendCommand(0);    // Column start address (0-127)
    sendCommand(127);  // Column end address (0-127)

    // 0x22: Page Address Command (1 Page = 8 Pixels high)
    sendCommand(0x22); 
    sendCommand(0);    // Page start address (0-7)
    sendCommand(7);    // Page end address (0-7)

    // After these commands, the internal RAM pointer is automatically 
    // reset to the top-left corner (Column 0, Page 0).

    for (size_t i = 0; i < bufferSize; i++)
    {
        sendData(FrameBuffer[i]);
    }
}

void OledGpuDriver::Initialize()
{
    pinMode(OLED_DC, OUTPUT);
    pinMode(OLED_CS, OUTPUT);
    pinMode(OLED_RESET, OUTPUT);
    pinMode(ERROR_LIGHT, OUTPUT);

    digitalWrite(ERROR_LIGHT, LOW);
    digitalWrite(OLED_RESET, LOW);
    delay(10);
    digitalWrite(OLED_RESET, HIGH);

    SPI.begin();
    SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));

    // --- SSD1306 OLED INITIALIZATION SEQUENCE ---

    // 1. Fundamental Command: Display OFF
    // Prevents "trash" data or noise from being visible on the screen during the setup process.
    sendCommand(0xAE); 

    // 2. Set Memory Addressing Mode
    // 0x20 is the command, 0x00 is the value for "Horizontal Addressing Mode".
    // In this mode, after you send a byte, the column address pointer increases automatically.
    // If it reaches the end of the row (127), it wraps around to the start of the next page (row).
    sendCommand(0x20); 
    sendCommand(0x00); 

    // 3. Set Multiplex Ratio
    // 0xA8 is the command, 0x3F (decimal 63) is the value.
    // This tells the controller how many "rows" to drive. 
    // For a 128x64 display, we need 64 rows (0 to 63).
    sendCommand(0xA8); 
    sendCommand(0x3F); 

    // 4. Set Display Offset
    // 0xD3 is the command, 0x00 is the value.
    // This shifts the display start line vertically. 0x00 means no vertical shift/scroll.
    sendCommand(0xD3); 
    sendCommand(0x00); 

    // 5. Set Display Start Line
    // 0x40 sets the RAM display start line to 0. 
    // This determines which line of the internal RAM is mapped to the top of the physical screen.
    sendCommand(0x40); 

    // 6. Set Segment Re-map (Horizontal Flip)
    // 0xA1 maps column address 127 to SEG0. 
    // Effectively, this flips the image horizontally (X-axis). 
    // Use 0xA0 if your image appears mirrored.
    sendCommand(0xA1); 

    // 7. Set COM Output Scan Direction (Vertical Flip)
    // 0xC8 scans from the last row (COM[N-1]) down to COM0.
    // Effectively, this flips the image vertically (Y-axis).
    // Use 0xC0 if your image is upside down.
    sendCommand(0xC8); 

    // 8. Set COM Pins Hardware Configuration
    // 0xDA is the command, 0x12 is the configuration for 128x64 displays.
    // This tells the controller how the physical wires are connected to the OLED glass.
    sendCommand(0xDA); 
    sendCommand(0x12); 

    // 9. Set Contrast Control
    // 0x81 is the command, 0x7F is the value (range 0x00 to 0xFF).
    // 0x7F is the middle-ground brightness (approx. 50% contrast).
    sendCommand(0x81); 
    sendCommand(0x7F); 

    // 10. Entire Display ON (Resume from RAM)
    // 0xA4 tells the display to show whatever is in the GDDRAM (internal memory).
    // (0xA5 would ignore RAM and turn every single pixel on regardless of data).
    sendCommand(0xA4); 

    // 11. Set Normal/Inverse Display
    // 0xA6 sets "Normal" mode: a '1' in RAM means the pixel is ON (white), '0' is OFF (black).
    // 0xA7 would make it "Inverse" (1 = black, 0 = white).
    sendCommand(0xA6); 

    // 12. Set Charge Pump (The most important step for 3.3V/5V usage)
    // 0x8D is the command, 0x14 is the value to ENABLE the internal DC-DC converter.
    // The OLED panel needs ~7.5V to light up. Since Arduino provides less, 
    // the Charge Pump "boosts" the voltage internally. Without this, the screen stays dead.
    sendCommand(0x8D); 
    sendCommand(0x14); 

    // 13. Display ON
    // The final command to activate the panel and start showing the RAM content.
    sendCommand(0xAF); 

    // 14. Clear Screen
    // Clears the "noise" (random bits) that exist in the controller's RAM when powered on.
    Clear();
    DrawFrame();
}

void OledGpuDriver::SetPixel(int16_t x, int16_t y, uint8_t val)
{
    if(x >= sizeX || x < 0 || y >= sizeY || y < 0)
    {
        digitalWrite(ERROR_LIGHT, HIGH);
        return;
    }
    digitalWrite(ERROR_LIGHT, LOW);
    uint16_t byteNeeded = x + (sizeY-1-y)/8*sizeX;
    uint8_t bitShift = 7 - y % 8;
        
    uint8_t neededCell = FrameBuffer[byteNeeded];
    
    uint8_t bitOperator = static_cast<uint8_t>(0x1) << bitShift;

    if(val)
    {
        FrameBuffer[byteNeeded] = neededCell | bitOperator;
    }
    else
    {
        FrameBuffer[byteNeeded] = neededCell & !bitOperator;
    }

} 


void OledGpuDriver::Clear()
{
    for (size_t i = 0; i < bufferSize; i++)
    {
        FrameBuffer[i] = 0x0;
    }
} 

bool OledGpuDriver::IsDotOnScreen(int16_t x, int16_t y)
{
    return x < sizeX && x >= 0 && y < sizeY && y >= 0;
}

void OledGpuDriver::sendCommand(uint8_t cmd) {
    digitalWrite(OLED_DC, LOW); 
    digitalWrite(OLED_CS, LOW);
    SPI.transfer(cmd);
    digitalWrite(OLED_CS, HIGH);
}

void OledGpuDriver::sendData(uint8_t data) {
    digitalWrite(OLED_DC, HIGH);
    digitalWrite(OLED_CS, LOW);
    SPI.transfer(data);
    digitalWrite(OLED_CS, HIGH);
}
