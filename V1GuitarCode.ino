/******************************************************************/
// Name: CloneHeroV1Code.ino
// Purpose: Sets led lights and uses controller HID to control guitar
// Created: 10/17/25
// Authors: Adam Wilkins
// Last to Update: Adam Wilkins
// Last Updated: 10/17/25
/******************************************************************/

/******************************************************************/
// Includes and Definitions
#include <Joystick.h>
#include <math.h>
/******************************************************************/


/******************************************************************/
// Create Joystick
Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_GAMEPAD,
  10, 0,                    // 10 buttons, 0 hat switches
  false, false, false,      // no x/y/z
  false, false, false,      // no rx/ry/rz
  false, false,             // no slider
  false, false, false);     // no DPAD
/******************************************************************/


/******************************************************************/
// Button pin mapping (frets, strum up/down, star, select)
const int buttonPins[10] = {
  9, 8, 7, 10, 16,  // Frets G, R, Y, B, O (0–4)
  6, 14,           // Strum up/down (5–6)
  5, 4             // Star power, select (7–8)
};
/******************************************************************/


/******************************************************************/
// Variables
bool lastState[10];

// RGB LED pins (common anode)
const int redPin = 3;
const int greenPin = 2;
const int bluePin = 15;

// Fret state buffer
bool frets[5];
/******************************************************************/

/******************************************************************/
// Setup Code
void setup() {
  for (int i = 0; i < 10; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastState[i] = HIGH;
  }

  Joystick.begin();

  pinMode(redPin, 255);
  pinMode(greenPin, 255);
  pinMode(bluePin, 255);
}
/******************************************************************/


/******************************************************************/
// Main Loop
void loop() {
  // Handle buttons
  for (int i = 0; i < 10; i++) {
    bool current = digitalRead(buttonPins[i]) == LOW;
    if (current != (lastState[i] == LOW)) {
      Joystick.setButton(i, current);
      lastState[i] = !current;
    }

    if (i < 5) {
      // Store fret states separately (for LED logic)
      frets[i] = current;
    }
  }

  delay(5);
}
/******************************************************************/