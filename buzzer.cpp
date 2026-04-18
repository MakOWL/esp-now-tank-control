#include "buzzer.h"


void buzzer_init(){
 pinMode(BUZZER_PIN,OUTPUT);
}

void buzzerStartup(){
  digitalWrite(BUZZER_PIN,HIGH);
  delay(500);
  digitalWrite(BUZZER_PIN,LOW);
}

void buzzerError(){
  digitalWrite(BUZZER_PIN,HIGH);
  delay(100);
  digitalWrite(BUZZER_PIN,LOW);
  delay(100);
}