#include "esp_now_utills.h"
#include "seven_segment.h"
#include "main_variables.h"

int waterLevel = 0;
unsigned long lastReceivedTime = 0;  // Will store millis() when data is received
const unsigned long timeoutDuration = 5000; // Timeout after 5 seconds
bool connectionError = false;

void initESPNow(){
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }
    Serial.println("ESP-NOW Initialized");
}

#if DEVICE_TYPE == SENDER
void sendTankData(const tank_data& data, const uint8_t* broadcastAddress) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (!esp_now_is_peer_exist(broadcastAddress)) {
        esp_now_add_peer(&peerInfo);
    }

    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t*)&data, sizeof(data));
    if (result == ESP_OK) {
        Serial.println("Sent successfully");
    } else {
        Serial.println("Failed to send");
    }
}


void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
    char macStr[18];
    snprintf(macStr, sizeof(macStr),
             "%02X:%02X:%02X:%02X:%02X:%02X",
             mac_addr[0], mac_addr[1], mac_addr[2],
             mac_addr[3], mac_addr[4], mac_addr[5]);

    Serial.print("Last Packet Sent to: ");
    Serial.println(macStr);
    Serial.print("Send status: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}
#endif

#if DEVICE_TYPE == RECIEVER
void onDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
    tank_data receivedData;
    memcpy(&receivedData, incomingData, sizeof(receivedData));

    if (receivedData.auth == AUTHEN_KEY && strcmp(receivedData.message, "TANK_DATA") == 0) {
        int percent = receivedData.levelPer;
        Serial.print("Received distance: ");
        Serial.print(receivedData.levelPer);
        Serial.println(" cm");
        waterLevel = receivedData.levelPer;

        lastReceivedTime = millis(); // Reset timer
        connectionError = false;     // Clear error

    } else {
        Serial.println("Invalid data received");
    }
}

void checkConnectionTimeout() {
    if (millis() - lastReceivedTime > timeoutDuration) {
        connectionError = true;
        error = true;
    }
}
#endif
