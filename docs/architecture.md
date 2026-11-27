# Architecture

## System overview

```mermaid
flowchart LR
    Hand[Visitor's hand] --> Sensors[3 proximity sensors in final display]
    Sensors --> Mega[Arduino Mega]
    Mega --> Lift[10 card-lift servos]
    Lift --> Cards[Minor information cards]
    Uno[Arduino Uno] --> Eyes[2 OLED eyes]
    Uno --> Paw[Continuous-rotation paw servo]
```

The final system arrangement above comes from the project write-up. The available Mega sketch is a **single-channel reference**, so its pin assignments and behavior should not be mistaken for the unpublished ten-servo installation. There is no board-to-board communication in either recovered sketch.

## Card-lift reference

A Pololu VL53L0X time-of-flight sensor measures hand distance. At or below **305 mm**, the target servo angle becomes **90°**; otherwise the rest target is **0°**. A **330 mm** nearby tolerance and **250 ms** hold reduce chatter when a hand moves around the boundary.

Motion follows a damped spring with response parameter **4.0**, rather than immediately jumping to an endpoint. Servo updates run every **10 ms**, with elapsed time capped at **50 ms**. The sensor uses a **33,000 µs** timing budget and a **50 ms** continuous measurement period; the loop checks readiness every **5 ms**. Serial diagnostics run at **115,200 baud**, approximately every **200 ms**.

Timeouts, invalid status, zero, and the 8190 range sentinel are rejected. Sensor initialization failure stops execution. These checks do not replace mechanical limits, servo power protection, or complete system fault handling.

## Scotty

The Uno runs the eyes and paw independently using `millis()` timing. Two SSD1306 **128 × 64** displays use U8g2 one-page buffers, rotated with `U8G2_R1`.

| Animation | Published behavior |
| --- | --- |
| Gaze | Pupil positions 20, 32, 44; randomized 120–300 ms updates |
| Blink | One-in-three random opportunity; seven-step closure/opening sequence at 30 ms per step |
| Paw | Four stages: right, stop, left, stop |
| Paw timing | 180 ms motion, 80 ms stop |
| Servo commands | 105 right, 75 left, 90 neutral |

The paw servo is continuous-rotation: these values control speed/direction, not absolute angle. Neutral may need calibration. An unconnected A0 supplies the random seed. I2C runs at 400 kHz. The recovered Scotty firmware animates continuously; visitor-triggered animation was a proposed improvement, not an implemented feature.

![Project block diagram](../assets/block-diagram.jpg)

## Extending to the final installation

A production multi-channel version still needs the actual sensor-to-pocket mapping, servo pin allocation, multiple-VL53L0X addressing/startup sequence, power budget, mechanical travel limits, and fault behavior. Preserve this reference as a known source baseline and implement extensions separately with measured hardware tests.
