#include "push_btn.h"
#include <Arduino.h>

bool lastButtonState = HIGH;  // Last state of the button
bool resetInProgress = false; // To avoid multiple resets at once

void init_btn(){
  pinMode(BTN_PIN,INPUT_PULLUP);
}

void checkButtonPress() {
  bool buttonState = digitalRead(BTN_PIN);

  // If button is pressed (low state)
  if (buttonState == LOW && lastButtonState == HIGH && !resetInProgress) {
    resetInProgress = true;
    Serial.println("Button pressed. Resetting ESP...");
    ESP.restart();  // Restart the ESP
  }
  
  // If button is released
  if (buttonState == HIGH) {
    resetInProgress = false;
  }

  // Update last button state
  lastButtonState = buttonState;
}