# Fabrication & Development

## Design intent

The client needed an engaging, maintainable way to introduce IDeATe minors and make printed information approachable. The team developed a compact tabletop display with ten visible card pockets, a recognizable Scotty character, and simple hand-wave interaction.

The initial size target was about **2 ft × 2 ft × 8 in**. The write-up records a **23 × 21.5 in** front panel. These are design notes, not a dimensioned manufacturing specification; measure the actual CAD before cutting.

## Enclosure and card lifts

The enclosure was modeled in SolidWorks and fabricated primarily from **3 mm acrylic**, with **6 mm** pieces for the trough/base. Each pocket has a servo-driven lift that raises the card stack. The chosen lift mechanism was tested by the team with **1–25 cards**. Cards remain accessible manually if the actuator is unavailable.

![Mechanism development](../assets/mechanisms.jpg)

A removable back exposes the Mega, breadboard, and wiring. A removable lower trough holds stickers or candy. Ten individual proximity sensors were reduced to three; decorative LEDs and card-pickup sensing were removed to focus on a reliable core interaction.

## Scotty

Layered laser-cut pieces form the character. Two OLEDs create expressive eyes, and a continuous-rotation servo drives the paw. The linked SolidWorks part and original DXF archive are preserved in `hardware/scotty/`, including alternate/prototype pieces. Not every file is necessarily part of the final assembly.

![CAD development](../assets/cad.jpg)

## Lessons from fabrication

- **Acrylic handling:** Removing cutouts cracked a frosted panel. A replacement was cut with backing removed from one side while retaining the other side's appearance.
- **Joining:** Hot glue and superglue were insufficient for the acrylic pockets. The team used B-7000 when acrylic cement was unavailable.
- **Service access:** The back was made removable so the electronics could be reached after assembly.
- **Wiring:** The breadboard was secured with hot glue under time constraints. A durable rebuild should evaluate soldered connections, strain relief, and labeled harnesses.
- **Structure:** Reinforcement runners/triangles were designed but not installed after the assembly held without them. Integrating supports into side panels would avoid disturbing wiring later.
- **Responsiveness:** Servo-to-card spacing affects perceived response time. Mechanical alignment and software tuning both matter.

## Before reproducing the design

Open and inspect each CAD/DXF file, check units and material thickness, account for laser kerf, and cut a small fit test. The linked `laser cutting parts - tests` folder is an archive of development files, not a certified final nesting plan. Confirm linkage travel and fastener access before gluing pockets or closing the back.

A practical assembly sequence is: verify dimensions and fit → build one pocket/lift → bench-test electronics → replicate validated mechanisms → mount enclosure/Scotty → route and label wiring → check access and travel → load cards and run repeated interaction tests. This sequence is repository guidance, not a verbatim record of the team's build order.
