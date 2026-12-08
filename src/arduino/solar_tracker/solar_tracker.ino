/*
 * Solar Tracking System — Dual-Axis Arduino Uno Controller (Arduino IDE)
 * Course: Innovation & Design Thinking Lab (AID 151)
 * Department of Applied Sciences, GNIOT, Greater Noida
 *
 * Implements the dual-axis LDR feedback algorithm from Sections 2.5 and 4.3-4.6
 * of the project report:
 *   - Four LDR voltage-divider sensors arranged in East, West, North, South
 *     quadrants around a cross-shaped divider.
 *   - Two servo motors for horizontal (azimuth) and vertical (elevation) axes.
 *   - Dead-band tolerance, low-light hold threshold, calibration offsets, and
 *     safe mechanical angle limits to avoid hunting and over-travel.
 *
 * Suggested Connections (Report Section 4.3):
 *   - LDR East  -> A0
 *   - LDR West  -> A1
 *   - LDR North -> A2
 *   - LDR South -> A3
 *   - Azimuth Servo Signal   -> D9
 *   - Elevation Servo Signal -> D10
 *   - Power -> Use a separate regulated servo supply with common GND
 *              (do NOT power high-current servos from the Arduino 5V pin).
 */

#include <Servo.h>

// -------------------- Pin Configuration (Report Section 4.3) -------------
const int LDR_EAST_PIN        = A0;
const int LDR_WEST_PIN        = A1;
const int LDR_NORTH_PIN       = A2;
const int LDR_SOUTH_PIN       = A3;

const int AZIMUTH_SERVO_PIN   = 9;
const int ELEVATION_SERVO_PIN = 10;

// -------------------- Calibration & Thresholds (Section 4.6) -------------
// Per-sensor offsets to equalize readings under a uniform light source.
const int OFFSET_EAST  = 0;
const int OFFSET_WEST  = 0;
const int OFFSET_NORTH = 0;
const int OFFSET_SOUTH = 0;

// Dead-band tolerance: ignore small light differences to prevent servo jitter.
const int TOLERANCE = 30;

// Minimum average ADC light level (0..1023) required to move; below this
// (e.g., night or heavy shadow), hold the current panel position.
const int MIN_LIGHT_THRESHOLD = 100;

// Step size (degrees) per update cycle and servo direction polarity (+1 or -1).
// Flip direction to -1 if a servo rotates away from the brighter LDR during calibration.
const int STEP_SIZE     = 1;
const int AZIMUTH_DIR   = 1;
const int ELEVATION_DIR = 1;

// -------------------- Mechanical Safety Limits (Degrees) -----------------
const int AZIMUTH_START   = 90;
const int ELEVATION_START = 90;

const int AZIMUTH_MIN     = 10;
const int AZIMUTH_MAX     = 170;
const int ELEVATION_MIN   = 15;
const int ELEVATION_MAX   = 165;

// -------------------- Sampling & Timing ----------------------------------
const int           SAMPLE_COUNT  = 5;
const unsigned long LOOP_DELAY_MS = 100;

// -------------------- Servo State ----------------------------------------
Servo azimuthServo;
Servo elevationServo;

int azimuthAngle   = AZIMUTH_START;
int elevationAngle = ELEVATION_START;

int readCalibratedLdr(int pin, int offset) {
  long total = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(pin);
    delay(2);
  }
  int avg = (int)(total / SAMPLE_COUNT) + offset;
  return constrain(avg, 0, 1023);
}

void setup() {
  Serial.begin(9600);

  azimuthAngle   = constrain(AZIMUTH_START, AZIMUTH_MIN, AZIMUTH_MAX);
  elevationAngle = constrain(ELEVATION_START, ELEVATION_MIN, ELEVATION_MAX);

  azimuthServo.attach(AZIMUTH_SERVO_PIN);
  elevationServo.attach(ELEVATION_SERVO_PIN);

  azimuthServo.write(azimuthAngle);
  elevationServo.write(elevationAngle);
  delay(500);

  Serial.println(F("=========================================================="));
  Serial.println(F("   Dual-Axis Solar Tracking System - Arduino Controller   "));
  Serial.println(F("=========================================================="));
  Serial.println(F("E    | W    | N    | S    | eH   | eV   | Az  | El  | Mode"));
  Serial.println(F("----------------------------------------------------------"));
}

void loop() {
  // 1. Read four LDR sensors with optional calibration offsets
  int east  = readCalibratedLdr(LDR_EAST_PIN, OFFSET_EAST);
  int west  = readCalibratedLdr(LDR_WEST_PIN, OFFSET_WEST);
  int north = readCalibratedLdr(LDR_NORTH_PIN, OFFSET_NORTH);
  int south = readCalibratedLdr(LDR_SOUTH_PIN, OFFSET_SOUTH);

  int avgLight        = (east + west + north + south) / 4;
  int horizontalError = east - west;
  int verticalError   = north - south;

  const char* mode = "HOLD";

  // 2. Check minimum light operating threshold (Report Section 4.5)
  if (avgLight < MIN_LIGHT_THRESHOLD) {
    mode = "LOW_LIGHT_HOLD";
  } else {
    bool moved = false;

    // 3. Adjust azimuth (horizontal axis) if |eH| > tolerance
    if (abs(horizontalError) > TOLERANCE) {
      int step = (horizontalError > 0 ? STEP_SIZE : -STEP_SIZE) * AZIMUTH_DIR;
      azimuthAngle = constrain(azimuthAngle + step, AZIMUTH_MIN, AZIMUTH_MAX);
      azimuthServo.write(azimuthAngle);
      moved = true;
    }

    // 4. Adjust elevation (vertical axis) if |eV| > tolerance
    if (abs(verticalError) > TOLERANCE) {
      int step = (verticalError > 0 ? STEP_SIZE : -STEP_SIZE) * ELEVATION_DIR;
      elevationAngle = constrain(elevationAngle + step, ELEVATION_MIN, ELEVATION_MAX);
      elevationServo.write(elevationAngle);
      moved = true;
    }

    if (moved) {
      mode = "TRACKING";
    }
  }

  // Serial telemetry for calibration and monitoring
  Serial.print(east);           Serial.print(F(" | "));
  Serial.print(west);           Serial.print(F(" | "));
  Serial.print(north);          Serial.print(F(" | "));
  Serial.print(south);          Serial.print(F(" | "));
  Serial.print(horizontalError); Serial.print(F(" | "));
  Serial.print(verticalError);  Serial.print(F(" | "));
  Serial.print(azimuthAngle);   Serial.print(F(" | "));
  Serial.print(elevationAngle); Serial.print(F(" | "));
  Serial.println(mode);

  // 5. Wait for a short interval and repeat
  delay(LOOP_DELAY_MS);
}
