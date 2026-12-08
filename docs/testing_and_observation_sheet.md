# Calibration & Prototype Testing Sheet

This sheet implements **Section 4.6 (Calibration)**, **Section 4.7 (Testing Procedure)**, and **Section 5 (Results and Discussion)** of the project report.

## 1. Calibration Steps (Section 4.6)

1. Place the panel facing a **uniform light source** and inspect `E`, `W`, `N`, and `S` readings in the Arduino IDE Serial Monitor (`9600` baud).
2. Adjust the physical LDR divider or set `OFFSET_EAST`, `OFFSET_WEST`, `OFFSET_NORTH`, and `OFFSET_SOUTH` in `solar_tracker.ino` so all four sensors give comparable readings under uniform light.
3. Cover one sensor at a time and confirm each servo moves the panel **toward** the brighter side; flip `AZIMUTH_DIR` or `ELEVATION_DIR` (`1` ↔ `-1`) if reversed.
4. Confirm mechanical end stops (`AZIMUTH_MIN..AZIMUTH_MAX`, `ELEVATION_MIN..ELEVATION_MAX`) manually before unattended testing.
5. Tune `TOLERANCE` so small sensor noise does not cause continuous servo hunting.

## 2. Performance Evaluation Formulas (Section 5.2)

- **Instantaneous Electrical Power:** $P = V \times I$ (Watts)
- **Energy over Test Period:** $E \approx \sum (P \times \Delta t)$ (Watt-hours, Wh)
- **Energy Gain:** $\text{Gain (\%)} = \frac{E_{\text{tracker}} - E_{\text{fixed}}}{E_{\text{fixed}}} \times 100\%$
- **Net Benefit Note:** Compare identical panels side by side under the same weather conditions and account for controller + motor energy consumption separately.

## 3. Observation Table for Actual Testing (Section 5.5)

> Note: No experimental measurements are claimed in the report; record live outdoor measurements below during side-by-side comparison testing.

| Time | Fixed `V` | Fixed `I` | Tracker `V` | Tracker `I` | Weather / Remarks |
| :---: | :---: | :---: | :---: | :---: | :--- |
| `09:00` | — | — | — | — | |
| `10:00` | — | — | — | — | |
| `11:00` | — | — | — | — | |
| `12:00` | — | — | — | — | |
| `13:00` | — | — | — | — | |
| `14:00` | — | — | — | — | |
| `15:00` | — | — | — | — | |
| `16:00` | — | — | — | — | |
