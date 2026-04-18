#ifndef ESP_NOW_UTILS_H
#define ESP_NOW_UTILS_H

#include <esp_now.h>
#include <WiFi.h>
#include "main_variables.h"

#define AUTHEN_KEY 1234

#define SENDER 1
#define RECIEVER 2

#define DEVICE_TYPE SENDER

const uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // Broadcast

struct tank_data{
  int levelPer;
  char message[12];
  int auth;
};

void initESPNow();

#if DEVICE_TYPE == SENDER
void sendTankData(const tank_data& data, const uint8_t* broadcastAddress);
void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
#endif

#if DEVICE_TYPE == RECIEVER
void onDataRecv(const uint8_t* mac, const uint8_t* incomingData, int len);
void checkConnectionTimeout();
#endif

#endif