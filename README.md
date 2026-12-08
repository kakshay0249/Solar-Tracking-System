# Solar Tracking System

**Innovation & Design Thinking Lab (`AID 151`) — Project Repository**  
Department of Applied Sciences, **Greater Noida Institute of Technology Engg. Institute (GNIOT)**, Greater Noida  
Affiliated to **Dr. A.P.J. Abdul Kalam Technical University (AKTU), Lucknow** | Session 2026–2027

---

## Project Overview

The **Solar Tracking System** is an automatic **dual-axis** photovoltaic tracking prototype designed to keep a solar panel oriented more directly toward incoming sunlight throughout the day. Four Light Dependent Resistors (**LDRs**) placed around a cross-shaped shade sense light intensity in four directions (**East, West, North, South**). An **Arduino Uno** reads the analog sensor signals, computes horizontal and vertical light imbalances with a dead-band tolerance, and drives two **servo motors** (azimuth and elevation) within safe mechanical limits.

- **Software / IDE Used:** **Arduino IDE** (`C / C++`)

### System Block Diagram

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

---

## Team & Guidance

- **Faculty Guide:** Dr. Firasat Hussain (Associate Professor, AS)
- **Dean First Year:** Dr. Mandhir Verma
- **Director:** Dr. Dheeraj Gupta

| S. No. | Student Name | Class Roll No. | College ID | Branch (1st Year) |
| :---: | :--- | :---: | :---: | :---: |
| 1 | Saurabh Kumar | `A9-68` | `2600936` | IT |
| 2 | Akshay Kumar | `A9-62` | `2600509` | IT |
| 3 | Vivek Musran | `A9-79` | `2602499` | IT |
| 4 | Aryan Mavi | `A9-24` | `2600582` | CSE |
| 5 | Aditya | `A9-14` | `2601937` | CSE |

---

## Repository Structure

```text
Solar-Tracking-System/
├── Solar_Tracking_System_Project_Report_With_QR.pdf  # Complete 18-page report with GitHub QR page (Page 12)
├── src/
│   └── arduino/solar_tracker/
│       └── solar_tracker.ino                         # Dual-axis LDR + servo controller (Arduino IDE)
├── docs/
│   ├── circuit_and_wiring.md                         # Components, pin plan, and safety checklist
│   └── testing_and_observation_sheet.md              # Calibration steps, formulas, and 09:00-16:00 test log
├── qr/
│   ├── GitHub_Repo_QR.png                            # Scannable QR code for this GitHub repository
│   ├── GitHub_Repo_QR_Page.pdf                       # Standalone printable QR appendix page
│   └── GitHub_Repo_QR_Page.png                       # High-res 300 DPI lossless PNG of the QR page
├── .gitignore
└── README.md
```

---

## Main Components

- **PV Solar Panel** — Converts incident sunlight into DC electrical energy.
- **Four LDR Sensors** — Placed around a cross-shaped divider to sense East, West, North, and South light intensity.
- **Arduino Uno** — Reads analog LDR voltage dividers (`A0–A3`) and executes the tracking algorithm.
- **Two Servo Motors** — Adjust horizontal (azimuth, `D9`) and vertical (elevation, `D10`) orientation.
- **Separate Regulated Servo Power Supply** — Supplies motor current safely with a common ground.
- **Mechanical Frame, Wires & Base** — Provides stable dual-axis movement and structural support.

---

## Quick Start (Arduino IDE)

1. **Wire the hardware** following [docs/circuit_and_wiring.md](docs/circuit_and_wiring.md) (connect LDRs to `A0–A3`, servos to `D9–D10`, and power servos from a separate regulated supply sharing a common ground).
2. **Upload in Arduino IDE:** Open [src/arduino/solar_tracker/solar_tracker.ino](src/arduino/solar_tracker/solar_tracker.ino) in **Arduino IDE**, select **Arduino Uno** and your COM port, and upload. Open **Serial Monitor** at `9600` baud.
3. **Calibrate & test:** Follow [docs/testing_and_observation_sheet.md](docs/testing_and_observation_sheet.md) to adjust sensor offsets, check servo rotation direction (`AZIMUTH_DIR` / `ELEVATION_DIR`), verify mechanical end stops, and record `Fixed V/I` vs `Tracker V/I` from `09:00` to `16:00`.

---

## Future Scope

- Add an IoT module (e.g., ESP32) for remote monitoring of voltage, current, power, and panel angles.
- Add GPS + RTC astronomical Sun-position backup during cloudy conditions.
- Integrate rain and wind sensors with an automatic safe stow position.
- Upgrade to geared motors/linear actuators with limit switches and MPPT energy harvesting.

---

## References

1. A. R. A. Rahman et al., *"A Review of Time-Based Solar Photovoltaic Tracking Systems,"* Information, vol. 14, no. 4, 2023.
2. J.-M. Wang and C.-L. Lu, *"Design and Implementation of a Sun Tracker with a Dual-Axis Single Motor for an Optical Sensor-Based Photovoltaic System,"* Sensors, vol. 13, no. 3, pp. 3157–3168, 2013.
3. *"Construction and Automation of a Microcontrolled Solar Tracker,"* Processes, vol. 8, no. 10, 2020.
4. K. S. Gaeid, M. N. Uddin, M. K. Mohamed, and O. N. Mohmmoud, *"Design and Implement of Dual Axis Solar Tracker System Based Arduino,"* Tikrit Journal of Engineering Sciences, vol. 27, no. 2, pp. 71–78, 2020.
5. S. Swami, R. Kumar, and N. Kumar, *"Dual Axis Solar Tracking System Using Arduino,"* Progress in Solar Energy and Engineering Systems, vol. 4, no. 1, pp. 34–36, 2020.
6. Arduino, *"Arduino Uno Rev3 — Documentation."*
7. Arduino, *"Servo Library."*
