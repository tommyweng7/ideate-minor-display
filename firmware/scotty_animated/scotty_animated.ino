/*
Project Title: Waving Scotty with Animated Eyes and Moving Arm

Description:
This Scotty two OLED displays to create animated eyes and a continuous rotation servo to move the Scotty's arm. The eyes randomly look left, right, and center, and blink at different intervals. The servo alternates between clockwise and counterclockwise movement to create a waving motion. 

Pin Mapping:

Arduino pin | Role   | Description
____________________________________________________________

A4          | I/O    | SDA for both OLED displays (I2C)
A5          | output | SCL for both OLED displays (I2C)
9           | output | Controls continuous rotation servo
5V          | power  | Supplies power to OLED displays
GND         | ground | Common ground for displays and servo
A0          | input  | Unconnected pin used for random seed

Libraries:
- Wire.h: I2C communication
- U8g2lib.h: OLED display graphics
- Servo.h: Servo motor control

Code Credit:
ChatGPT (OpenAI) was used to assist with writing and refining the Arduino code, including OLED eye animation and timing logic.

Code released to the public domain by the author, 10/12/2023
 
*/

#include <Wire.h>
#include <U8g2lib.h>
#include <Servo.h>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C leftEye(U8G2_R1, U8X8_PIN_NONE);
U8G2_SSD1306_128X64_NONAME_1_HW_I2C rightEye(U8G2_R1, U8X8_PIN_NONE);

Servo handServo;
const int SERVO_PIN = 9;

const int SERVO_STOP = 90;
const int SERVO_RIGHT = 105;
const int SERVO_LEFT = 75;

const unsigned long WAVE_TIME = 180;
const unsigned long STOP_TIME = 80;

int waveStage = 0;
unsigned long lastWaveChange = 0;

int pupilX = 32;
int eyelid = 0;

unsigned long lastEyeUpdate = 0;
unsigned long nextEyeAction = 0;

bool blinking = false;
int blinkFrame = 0;

const int blinkPositions[] = {0, 40, 80, 128, 80, 40, 0};

void drawEye(U8G2 &oled, int x, int lid) {
  oled.firstPage();

  do {
    oled.setDrawColor(0);
    oled.drawBox(0, 0, 64, 128);

    oled.setDrawColor(1);
    oled.drawDisc(x, 92, 7);

    if (lid > 0) {
      oled.setDrawColor(0);
      oled.drawBox(0, 0, 64, lid);
    }
  } while (oled.nextPage());
}

void drawBothEyes() {
  drawEye(leftEye, pupilX, eyelid);
  drawEye(rightEye, pupilX, eyelid);
}

void updateServo(unsigned long now) {
  unsigned long duration = (waveStage % 2 == 0) ? WAVE_TIME : STOP_TIME;

  if (now - lastWaveChange >= duration) {
    lastWaveChange = now;
    waveStage = (waveStage + 1) % 4;

    switch (waveStage) {
      case 0:
        handServo.write(SERVO_RIGHT);
        break;
      case 1:
        handServo.write(SERVO_STOP);
        break;
      case 2:
        handServo.write(SERVO_LEFT);
        break;
      case 3:
        handServo.write(SERVO_STOP);
        break;
    }
  }
}

void updateEyes(unsigned long now) {
  if (blinking) {
    if (now - lastEyeUpdate >= 30) {
      lastEyeUpdate = now;

      eyelid = blinkPositions[blinkFrame];
      drawBothEyes();
      blinkFrame++;

      if (blinkFrame >= 7) {
        blinking = false;
        blinkFrame = 0;
        eyelid = 0;
        nextEyeAction = now + random(120, 400);
      }
    }
    return;
  }

  if (now >= nextEyeAction) {
    int positions[] = {20, 32, 44};

    pupilX = positions[random(0, 3)];
    eyelid = 0;

    drawBothEyes();

    if (random(0, 3) == 0) {
      blinking = true;
      blinkFrame = 0;
      lastEyeUpdate = now;
    }

    nextEyeAction = now + random(120, 300);
  }
}

void setup() {
  Wire.begin();

  leftEye.setI2CAddress(0x3C * 2);
  rightEye.setI2CAddress(0x3D * 2);

  leftEye.begin();
  rightEye.begin();

  Wire.setClock(400000);
  randomSeed(analogRead(A0));

  drawBothEyes();
  nextEyeAction = millis() + 200;

  handServo.attach(SERVO_PIN);
  handServo.write(SERVO_RIGHT);
  lastWaveChange = millis();
}

void loop() {
  unsigned long now = millis();

  updateServo(now);
  updateEyes(now);
}
