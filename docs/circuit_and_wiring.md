# Circuit, Pinout & Safety Guide

This guide matches **Section 2.4 (Main Components)**, **Section 3.5 (Environmental and Safety Considerations)**, and **Section 4.3 (Suggested Connection Plan)** of the project report.

- **Software / IDE Used:** **Arduino IDE** (`C / C++`, `Servo.h`)

## 1. System Block Diagram

```text
  +----------+     +------------------+     +-------------+
  | Sunlight | --> | Four LDR Sensors | --> | Arduino Uno |
  +----------+     | (E, W, N, S)     |     | (A0..A3)    |
                   +------------------+     +-------------+
                                                   |
  +----------+     +------------------+     +------------------+
  | PV Panel | <-- | Two-Axis Frame   | <-- | Two Servo Motors |
  +----------+     +------------------+     | (D9, D10)        |
                                            +------------------+
```

## 2. Suggested Arduino Connection Plan (Section 4.3)

| Module | Suggested Arduino Connection | Purpose |
| :--- | :--- | :--- |
| **LDR East output** | `A0` | Horizontal east-side light voltage divider |
| **LDR West output** | `A1` | Horizontal west-side light voltage divider |
| **LDR North output** | `A2` | Vertical north-side light voltage divider |
| **LDR South output** | `A3` | Vertical south-side light voltage divider |
| **Azimuth servo signal** | `D9` | Controls horizontal rotation |
| **Elevation servo signal** | `D10` | Controls vertical tilt |
| **Ground** | Common `GND` | Shared ground between Arduino and separate servo power supply |

> **LDR Voltage Divider Note:** Each LDR is connected in series with a suitable fixed resistor between `5V` and `GND`, with the midpoint connected to `A0–A3`. Place a small cross-shaped shade/divider between the four LDRs so off-axis sunlight creates a clear difference between opposing pairs.

## 3. Control Logic Summary (Section 2.5)

- `horizontal_error = East - West` (`eH`)
- `vertical_error = North - South` (`eV`)
- Hold current position when average light is below `MIN_LIGHT_THRESHOLD`.
- Move azimuth/elevation servo by a small step only when `|eH| > tolerance` or `|eV| > tolerance`.
- Constrain both servo angles to safe mechanical bounds (`AZIMUTH_MIN..AZIMUTH_MAX`, `ELEVATION_MIN..ELEVATION_MAX`).

## 4. Safety Checklist (Section 3.5)

1. Use a **stable base** and secure all moving mechanical joints before outdoor testing.
2. Keep the PV panel weight and friction within the **torque and load limits** of the selected servos.
3. Use a **separate regulated power supply** and common ground for the servo motors — **do not power high-current servos directly from the Arduino 5 V pin**.
4. Protect electronics from rain, dust, short circuits, and excessive heat.
5. **Do not look directly at the Sun** while installing or aligning the prototype.
