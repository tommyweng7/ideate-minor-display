# Setup & Wiring

## Hardware inventory

| Component | Documented final arrangement | Reference sketch |
| --- | --- | --- |
| Arduino Mega | Card-lift controller | One lift channel |
| VL53L0X time-of-flight sensor | 3 sensors | 1 sensor |
| Positional hobby servo | 10 card pockets | 1 servo |
| Arduino Uno | Scotty controller | Included |
| SSD1306 128 × 64 I2C OLED | 2 eyes | Addresses 0x3C and 0x3D |
| Continuous-rotation servo | Waving paw | Included |
| Acrylic, fasteners, wiring, breadboards | Enclosure and assembly | See fabrication guide |

Servo models, exact power supply rating, fastener quantities, and a final complete BOM are not given in the published source. Select replacements from measured load and stall-current requirements.

## Card-lift pin map — Mega reference only

| Connection | Pin |
| --- | --- |
| Sensor SDA | 20 / SDA |
| Sensor SCL | 21 / SCL |
| Sensor XSHUT | 31 |
| Servo signal | 30 |
| Grounds | Shared common ground |

XSHUT is pulled LOW for reset and then released by setting the pin to INPUT. Do not change this to driving a 5 V HIGH without checking the specific breakout's logic-voltage limits. Verify sensor power and level shifting against its manufacturer's documentation.

## Scotty pin map — Uno

| Connection | Pin / address |
| --- | --- |
| Both OLED SDA | A4 / SDA |
| Both OLED SCL | A5 / SCL |
| First OLED | 0x3C |
| Second OLED | 0x3D |
| Paw servo signal | 9 |
| Random seed | A0 left unconnected |
| Grounds | Shared common ground |

The displays must have distinct addresses. Two fixed-0x3C modules will not work as written; use address-selectable modules or redesign the bus. U8g2 expects the address shifted left once (`address * 2`), which the original code already does.

Use a regulated servo supply appropriate for the actual motors and simultaneous stall current. Do not assume the Arduino USB/5 V pin can power the full servo bank. Join signal and supply grounds; verify polarity before applying power. Keep actuator travel clear and test a disconnected mechanism before attaching a loaded lift or paw.

## Software

Tested dependency versions:

- Arduino CLI **1.5.1**
- Arduino AVR Boards **1.8.8**
- Servo **1.3.0**
- Pololu VL53L0X **1.3.1**
- U8g2 **2.36.19**

`Wire` and math support come with the platform. The setup script installs the core and libraries into the user's Arduino environment. The compile script builds both sketches without uploading.

```sh
./scripts/setup.sh
./scripts/compile.sh
arduino-cli board list
```

To upload, replace the example port with the board's actual port. Upload each sketch to its matching board:

```sh
arduino-cli upload --port /dev/cu.YOUR_MEGA --fqbn arduino:avr:mega firmware/card_lift_reference
arduino-cli upload --port /dev/cu.YOUR_UNO --fqbn arduino:avr:uno firmware/scotty_animated
```

For the card lift, open a 115200-baud serial monitor, confirm valid distances, then test threshold entry/release. Adjust travel only after checking linkage clearance. For Scotty, confirm both eyes first, then calibrate the paw's neutral stop around 90 if it drifts. Tune motion duration conservatively to avoid snagging wiring.
