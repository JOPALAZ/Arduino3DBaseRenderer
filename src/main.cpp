#include <Arduino.h>
#include "Gpu.h"
#include "Rotator.h"
#include "OledGpuDriver.h"
#include "Cube.h"
#include "Tetrahedron.h"
#include "Vector3i32b.h"

#define normalize(a) ((a) < 550 && (a) > 480)? 511 : (a); 

Gpu<OledGpuDriver> gpu;
Cube cube1(50, {-100,20,0});
Cube cube2(50,{100,20,0});
Tetrahedron tetrahedron(50,{0,-200,0});
Vector3i rotationAngle = {0,0,0};
Vector3i cameraPos = {0,0,-150};
Vector3i cameraAngle = {0,0,0};
bool ramset = true;

const int16_t STICK_TOLERANCE = 128;

char textBuffer[128];

void setup() {
  Serial.begin(9600); 
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  pinMode(A2, INPUT);
  pinMode(A3, INPUT);
  gpu.Initialize();
  cube1.Rotate(rotationAngle,cameraPos, cameraAngle);
  cube2.Rotate(rotationAngle,cameraPos, cameraAngle);
  tetrahedron.Rotate(rotationAngle,cameraPos, cameraAngle);
}

void loop() {
  rotationAngle.x++;
  rotationAngle.y++;
  rotationAngle.z++;

  cube1.Rotate(rotationAngle, cameraPos, cameraAngle);
  cube2.Rotate({(int16_t)(rotationAngle.x/2), (int16_t)(rotationAngle.y/2), (int16_t)(rotationAngle.z/2)}, cameraPos, cameraAngle);
  tetrahedron.Rotate({0,0,0},cameraPos, cameraAngle);
  cube1.Draw(gpu, {63,31});
  cube2.Draw(gpu, {63,31});
  tetrahedron.Draw(gpu, {63,31});
  gpu.DrawFrame();
  gpu.Clear();
  
  int16_t stickRotateX = normalize(analogRead(A0));
  int16_t stickRotateY = normalize(analogRead(A1));

  int16_t stickMoveX = normalize(analogRead(A2));
  int16_t stickMoveY = normalize(analogRead(A3));
  
  cameraAngle.x += stickRotateX/STICK_TOLERANCE-3;
  cameraAngle.y -= stickRotateY/STICK_TOLERANCE-3;

  Vector3i cameraMoveVec = {(int16_t)(stickMoveX / STICK_TOLERANCE - 3), 0, (int16_t)(stickMoveY / STICK_TOLERANCE - 3)};

  cameraPos = cameraPos + Rotator::rotateVec3Around(cameraMoveVec, {0,0,0}, cameraAngle);

  // 

  // cameraPos.x += moveX;

  // auto str = String(F(" dX: %i | moveX: %i | cosX: %i | cameraAngle.x: %i | cameraPos.x %i"));


  // snprintf(textBuffer, 128, str.c_str(),stickMoveXt,moveX, c, cameraAngle.y, cameraPos.x);

  // Serial.println(textBuffer);

  if(cameraAngle.x <= -63)
  {
    cameraAngle.x = -63;
  }
  else if(cameraAngle.x > 63)
  {
    cameraAngle.x = 63;
  }
  cameraAngle.y &= 0xFF;
  cameraAngle.z &= 0xFF;

  rotationAngle.x &= 0xFF; 
  rotationAngle.y &= 0xFF;
  rotationAngle.z &= 0xFF;
}
