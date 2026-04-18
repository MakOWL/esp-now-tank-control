#include "seven_segment.h"

TM1637Display displayModule(CLK, DIO); // Create TM1637 display object

void init_segment() {
    displayModule.setBrightness(5);  // Set default brightness
    Serial.println("7-segment display initialized.");
}

void display(int num){
     displayModule.showNumberDec(num, true, 4, 0);
}

void displayHELO() {
    // 7-segment encoding for H, E, L, O
    uint8_t data[] = {
        0b01110110, // H
        0b01111001, // E
        0b00111000, // L
        0b00111111  // O
    };

    // Display "HELO" on the 4-digit 7-segment display
    displayModule.setSegments(data);
}

void displayError1() {
  Serial.println("Communication error!!!!");
    uint8_t data[] = {
        0b00000000,  
        0b00000000, 
        0b01111001, // E
        0b00000110  // 1
    };
    displayModule.setSegments(data);
}