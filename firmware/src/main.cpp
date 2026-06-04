#include <Arduino.h>

// Segment pins (SEG_A to SEG_H) — connect J1 pins to these GPIOs
#define SEG_A  13
#define SEG_B  12
#define SEG_C  14
#define SEG_D  27
#define SEG_E  26
#define SEG_F  25
#define SEG_G  33
#define SEG_H  32  // decimal point

// Digit select pins — connect J3 pins to these GPIOs
// BC847 transistor: HIGH = digit ON (base driven high → transistor on → cathode pulled low)
#define DIG_0  19
#define DIG_1  18
#define DIG_2   5
#define DIG_3  17

const uint8_t SEG_PINS[] = { SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G, SEG_H };
const uint8_t DIG_PINS[] = { DIG_0, DIG_1, DIG_2, DIG_3 };

// Segment encoding: bits 0-7 = A B C D E F G H
//                   1 = segment ON
const uint8_t DIGITS[10] = {
  0b00111111, // 0 — A B C D E F
  0b00000110, // 1 — B C
  0b01011011, // 2 — A B D E G
  0b01001111, // 3 — A B C D G
  0b01100110, // 4 — B C F G
  0b01101101, // 5 — A C D F G
  0b01111101, // 6 — A C D E F G
  0b00000111, // 7 — A B C
  0b01111111, // 8 — A B C D E F G
  0b01101111, // 9 — A B C D F G
};

const uint8_t SEG_BLANK = 0x00;
const uint8_t SEG_DASH  = 0b01000000; // G only

uint16_t displayValue = 0;   // 0–9999
bool     showDp[4]    = { false, false, false, false };

// Write a byte pattern to the segment pins
void writeSegments(uint8_t pattern) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(SEG_PINS[i], (pattern >> i) & 0x01);
  }
}

// Turn all digit selects off
void allDigitsOff() {
  for (int i = 0; i < 4; i++) digitalWrite(DIG_PINS[i], LOW);
}

// Call in a tight loop — refreshes one digit per call, cycles through all 4
void refreshDisplay() {
  static uint8_t current = 0;

  uint16_t val = displayValue;
  uint8_t digits[4] = {
    (uint8_t)((val / 1000) % 10),
    (uint8_t)((val / 100)  % 10),
    (uint8_t)((val / 10)   % 10),
    (uint8_t)( val         % 10),
  };

  uint8_t pattern = DIGITS[digits[current]];
  if (showDp[current]) pattern |= 0x80; // set H (decimal point) bit

  allDigitsOff();
  writeSegments(pattern);
  digitalWrite(DIG_PINS[current], HIGH);

  delayMicroseconds(2500); // ~2.5 ms per digit → ~100 Hz refresh

  current = (current + 1) % 4;
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 8; i++) {
    pinMode(SEG_PINS[i], OUTPUT);
    digitalWrite(SEG_PINS[i], LOW);
  }
  for (int i = 0; i < 4; i++) {
    pinMode(DIG_PINS[i], OUTPUT);
    digitalWrite(DIG_PINS[i], LOW);
  }
}

void loop() {
  // Demo: count 0–9999 and repeat
  static uint32_t lastUpdate = 0;

  if (millis() - lastUpdate >= 500) {
    displayValue = (displayValue + 1) % 10000;
    // Show decimal point after digit 1 (e.g. "12.34" style) — optional
    showDp[1] = false;
    lastUpdate = millis();
  }

  refreshDisplay();
}
