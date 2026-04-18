#include <NewPing.h>
#include "seven_segment.h"
#include "esp_now_utills.h"
#include "pins.h"
#include "main_variables.h"

NewPing sonar(TRIG_PIN, ECHO_PIN, TANK_HEIGHT);

int distance = 0;
int waterPercentage = 0;

void sonar_measure() {
  int validCount = 0;
  int total = 0;

  for (int i = 0; i < 3; i++) {
    delay(MEASURE_DELAY);
    int reading = sonar.ping_cm();
    if (reading > 0) {
      total += reading;
      validCount++;
    }
  }

  if (validCount > 0) {
    distance = total / validCount;
    int waterLevel = TANK_HEIGHT - distance;
    waterPercentage = (waterLevel * 100) / TANK_HEIGHT;

    Serial.print("Water Level: ");
    Serial.print(waterLevel);
    Serial.print(" cm (");
    Serial.print(waterPercentage);
    Serial.println("% full)");
    display(waterPercentage);
  } else {
    Serial.println("No valid reading plase ignore this message");
    waterPercentage = 404;  // Send 0 as a fallback
    //display(0);
  }
}

void setup() {
  Serial.begin(9600);
  initESPNow();
  init_segment();
}

void send_tank_data_esp_now() {
  tank_data data;
  data.levelPer = waterPercentage;
  strcpy(data.message, "TANK_DATA");
  data.auth = AUTHEN_KEY;

  sendTankData(data, broadcastAddress);

  Serial.print("Water Level percentage Sent: ");
  Serial.println(data.levelPer);

  Serial.print("Message Sent: ");
  Serial.println(data.message);

  Serial.print("Authenticator Sent: ");
  Serial.println(data.auth);
}

void loop() {
  sonar_measure();
  send_tank_data_esp_now();
  delay(1000); // Optional: avoid flooding the network
}
