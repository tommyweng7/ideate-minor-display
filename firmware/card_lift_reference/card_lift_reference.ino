/*
Project Title: Proximity Activated Servo with Smooth Motion

Description:
This project uses a VL53L0X distance sensor and a servo motor to move a
mechanism when an object comes close. When an object is within about one foot,
the servo moves 90 degrees to the active position. When the object leaves, the
servo returns to rest. A damped spring calculation makes the motion smooth, and
a short hold time and a wider release distance prevent jitter at the boundary.

Pin Mapping:

Arduino pin | Role   | Description
____________________________________________________________

20          | I/O    | SDA for VL53L0X distance sensor (I2C)
21          | output | SCL for VL53L0X distance sensor (I2C)
30          | output | Controls servo
31          | output | XSHUT reset for distance sensor (released as input)
5V          | power  | Supplies power to sensor and servo
GND         | ground | Common ground for sensor and servo

Libraries:
- Wire.h: I2C communication
- VL53L0X.h: Distance sensor control
- Servo.h: Servo motor control
- math.h: Absolute value for motion settling

Code Credit:
ChatGPT (OpenAI) was used to assist with writing and refining the Arduino code,
including sensor polling, proximity detection, and smooth servo motion.

Code released to the public domain by the author, 11/16/2026

*/

#include <Wire.h>
#include <VL53L0X.h>
#include <Servo.h>
#include <math.h>

VL53L0X sensor;
Servo myServo;

const byte SERVO_PIN = 30;
const byte XSHUT_PIN = 31;

// These positions are 90 degrees apart.
// Change both if your mechanism needs different endpoints.
const float REST_ANGLE = 0.0f;
const float ACTIVE_ANGLE = 90.0f;

// One foot = 304.8 mm.
const uint16_t ENTER_MM = 305;

// Slightly farther release point prevents jitter at the boundary.
const uint16_t LEAVE_MM = 330;

// Lower = slower and floatier. Try 3.0 to 6.0.
const float RESPONSE = 4.0f;

float angle = REST_ANGLE;
float velocity = 0.0f;

bool objectClose = false;

unsigned long lastMotionTime = 0;
unsigned long lastSensorPoll = 0;
unsigned long lastNearbyTime = 0;
unsigned long lastPrintTime = 0;

void setup() {
 Serial.begin(115200);

 // Reset sensor without driving XSHUT HIGH at 5 V.
 digitalWrite(XSHUT_PIN, LOW);
 pinMode(XSHUT_PIN, OUTPUT);
 delay(10);

 // Release XSHUT; assumes the breakout has an onboard pull-up.
 pinMode(XSHUT_PIN, INPUT);
 delay(10);

 Wire.begin();

 sensor.setTimeout(100);

 if (!sensor.init()) {
   Serial.println(
     F("Sensor not found. Check model, power, SDA 20 and SCL 21.")
   );
   while (true) {
     delay(100);
   }
 }

 sensor.setMeasurementTimingBudget(33000);
 sensor.startContinuous(50);

 // Set the initial command before enabling the servo signal.
 myServo.write((int)REST_ANGLE);
 myServo.attach(SERVO_PIN);

 lastMotionTime = millis();
 Serial.println(F("Ready. Distance readings are in millimeters."));
}

void loop() {
 unsigned long now = millis();

 // Poll for a completed measurement without waiting for each reading.
 if (now - lastSensorPoll >= 5) {
   lastSensorPoll = now;

   uint8_t ready =
     sensor.readReg(VL53L0X::RESULT_INTERRUPT_STATUS);

   if (sensor.last_status == 0 && (ready & 0x07)) {
     uint16_t distance =
       sensor.readRangeContinuousMillimeters();

     bool timedOut = sensor.timeoutOccurred();
     bool readingOK =
       !timedOut && sensor.last_status == 0 &&
       distance > 0 && distance < 8190;

     if (readingOK) {
       if (!objectClose && distance <= ENTER_MM) {
         objectClose = true;
       }

       if (objectClose && distance <= LEAVE_MM) {
         lastNearbyTime = now;
       }

       if (now - lastPrintTime >= 200) {
         lastPrintTime = now;
         Serial.print(F("Distance: "));
         Serial.print(distance);
         Serial.print(F(" mm | Close: "));
         Serial.println(objectClose ? F("YES") : F("NO"));
       }
     }
   }
 }

 // Return after 250 ms without a nearby reading.
 // This also handles brief dropouts without twitching.
 if (objectClose && now - lastNearbyTime > 250) {
   objectClose = false;
 }

 // Update motion every 10 ms.
 if (now - lastMotionTime >= 10) {
   float dt = (now - lastMotionTime) / 1000.0f;
   lastMotionTime = now;

   // Keep the motion calculation stable after an unexpected delay.
   if (dt > 0.05f) {
     dt = 0.05f;
   }

   float target = objectClose ? ACTIVE_ANGLE : REST_ANGLE;

   // Damped spring: smoothly accelerates and decelerates.
   float acceleration =
     RESPONSE * RESPONSE * (target - angle)
     - 2.0f * RESPONSE * velocity;

   velocity += acceleration * dt;
   angle += velocity * dt;

   // Keep commands within the intended travel range.
   if (angle < REST_ANGLE) {
     angle = REST_ANGLE;
     velocity = 0;
   }

   if (angle > ACTIVE_ANGLE) {
     angle = ACTIVE_ANGLE;
     velocity = 0;
   }

   if (fabsf(target - angle) < 0.1f &&
       fabsf(velocity) < 0.2f) {
     angle = target;
     velocity = 0;
   }

   myServo.write((int)(angle + 0.5f));
 }
}
