// main_variables.h
#ifndef MAIN_VARIABLES_H
#define MAIN_VARIABLES_H

#include <Arduino.h>

// Constants
#define TANK_HEIGHT 35
#define MEASURE_DELAY 500


extern int distance;
extern int waterPercentage;

// Error varriables 
extern unsigned long lastReceivedTime;  // Will store millis() when data is received
extern const unsigned long timeoutDuration; // Timeout after 5 seconds
extern bool connectionError; // for connection error
extern bool error;

#endif
