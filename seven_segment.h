#ifndef SEVEN_SEGMENT_H
#define SEVEN_SEGMENT_H

#include <Arduino.h>
#include <TM1637Display.h>
#include "pins.h" 

void init_segment();
void display(int num);
void displayHELO();

void displayError1();


#endif
