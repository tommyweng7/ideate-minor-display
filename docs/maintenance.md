# Maintenance & Known Limitations

## Routine care

Refill card pockets without packing them tightly, check that each stack moves freely, and clear the paw's travel area. Disconnect power before reaching behind moving parts or repairing wiring. Inspect pocket joints, servo mounts, loose connectors, and the removable back periodically.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| Lift never responds | Correct Mega sketch, sensor power/I2C, XSHUT pin 31, valid serial readings |
| Lift chatters or lags | Hand distance, 305/330 mm thresholds, 250 ms hold, card friction and linkage spacing |
| Servo resets the board | Supply capacity, shared ground, connector integrity, stall or binding |
| One eye is missing | Distinct 0x3C/0x3D addresses, wiring, power, matching SSD1306 hardware |
| Paw drifts at rest | Continuous-rotation servo neutral calibration near command 90 |
| Paw is noisy | Binding, mounting resonance, motion speed/duration; visitor-triggering is a future option |
| Acrylic pocket loosens | Joint condition and mechanical support; do not force the loaded lift |

## What remains unpublished

The repository does not contain the final three-sensor/ten-servo controller, final pin map, exact sensor grouping, full power specification, or a quantity-complete purchasing list. CAD includes tests and alternate versions. Original diagrams are contextual records and may depict intermediate states; use the recovered sketch pin tables for those specific sketches.

Compilation verifies compatibility with the listed board/core/library versions, not wiring, mechanical performance, electrical loading, or safe unattended operation. The flash/RAM figures in the README are local compile results from November 27, 2026.

## Useful next steps

1. Recover and archive the deployed Mega firmware and final wiring map.
2. Document actual servo models, supply capacity, and measured peak current.
3. Add explicit motion limits and a defined response to sensor faults.
4. Validate all ten pockets together at minimum and maximum card loads.
5. Improve connectors, strain relief, enclosure support, and service labels.
6. Consider proximity-triggered Scotty animation to reduce continuous servo noise.

These are proposed improvements, not claims about completed features.
