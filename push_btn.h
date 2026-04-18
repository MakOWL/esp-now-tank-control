#ifndef PUSH_BTN_H
#define PUSH_BTN_H
#include "pins.h"

extern bool lastButtonState;
extern bool resetInProgress;


void init_btn();
void checkButtonPress();



#endif
