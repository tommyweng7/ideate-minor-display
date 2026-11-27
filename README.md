# IDeATe Minor Display

An interactive information display that invites students to explore CMU IDeATe's minors: wave a hand, lift a card, and meet an animated Scotty.

![The completed display and project team](assets/team.jpg)

**Dewberries — Maya, Selina, and Tommy (Tom Weng)** · **November 2026**  
Client: **Ryan McKelvey, IDeATe academic coordinator**. Built for the IDeATe lobby in Hunt Library, where it is now a permanent fixture.

## The experience

Ten card pockets present information about IDeATe minors. Proximity sensors trigger servo-driven lifts, making the cards easier to notice and pick up. A layered acrylic Scotty adds two animated OLED eyes and a waving paw. A removable lower trough holds stickers or candy, while a removable back provides access for maintenance.

This project combines embedded programming, interaction design, mechanical prototyping, SolidWorks CAD, laser-cut acrylic fabrication, and client-driven iteration.

## What's here

- **Two original Arduino sketches** recovered from the team's published documentation.
- **SolidWorks and DXF design files**, including the linked prototype/test cut files.
- **Setup and wiring guides**, firmware behavior, fabrication notes, maintenance guidance, and source attribution.
- **Project photographs**, a short demonstration clip, and repeatable compile scripts.

> **Firmware scope:** The final write-up describes **three sensors and ten card-lift servos**. The published card-lift sketch controls **one sensor and one servo**. This repository preserves that reference sketch and the separate Scotty sketch; the final multi-channel controller, exact final wiring, and complete procurement BOM were not published. They are not reconstructed or invented here.

## Quick start

Install [Arduino CLI](https://arduino.github.io/arduino-cli/latest/installation/), then run:

```sh
./scripts/setup.sh
./scripts/compile.sh
```

Or open each `.ino` in Arduino IDE with the libraries listed in [Setup & Wiring](docs/setup-and-wiring.md). Use **Arduino Mega 2560** for `card_lift_reference` and **Arduino Uno** for `scotty_animated`.

Both sketches were compiled successfully with Arduino CLI 1.5.1, AVR core 1.8.8, Servo 1.3.0, VL53L0X 1.3.1, and U8g2 2.36.19. No physical hardware test was performed while preparing this repository.

| Sketch | Target | Flash | Static RAM |
| --- | --- | --- | --- |
| Card lift reference | Mega 2560 | 12,520 bytes (4%) | 595 bytes (7%) |
| Scotty animated | Uno | 11,164 bytes (34%) | 896 bytes (43%) |

## Explore the project

| Guide | Contents |
| --- | --- |
| [Architecture](docs/architecture.md) | Interaction, boards, timing, and control logic |
| [Setup & Wiring](docs/setup-and-wiring.md) | Parts, pin maps, dependencies, flashing, calibration |
| [Fabrication & Development](docs/fabrication.md) | Acrylic enclosure, mechanisms, iteration, assembly |
| [Maintenance & Limitations](docs/maintenance.md) | Troubleshooting and remaining engineering work |
| [Sources & Credits](docs/sources.md) | Original documentation, design files, code provenance |
| [Hardware files](hardware/README.md) | CAD inventory and fabrication caveats |

![Display](assets/display.jpg)

[Watch the short card-lift demonstration](assets/card-wave.mp4) · [Original project documentation](https://sites.google.com/andrew.cmu.edu/60-223-f26/client-project-documentation/dewberries-ideate-minor-display-for-ryan) · [Tom's portfolio](https://tom-weng-portfolio.thomasjweng2019.chatgpt.site/art/cmu-minor-display/)

## Credits and reuse

The original project is a team effort. Original firmware comments and credits are preserved, including their stated public-domain status and AI assistance attribution. CAD, photography, and third-party libraries have different ownership; see [NOTICE](NOTICE.md) before reuse.
