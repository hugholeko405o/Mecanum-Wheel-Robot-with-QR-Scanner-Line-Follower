// Callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
  if (status == 0) {
    success = "Delivery Success :)";
  } else {
    success = "Delivery Fail :(";
  }
}


// Callback when data is received
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
  memcpy(&incomingReadings, incomingData, sizeof(incomingReadings));
  Serial.print("Bytes received: ");
  Serial.println(len);
  keepRunning = incomingReadings.temp;
  incomingHum = incomingReadings.hum;
  
  Serial.print("Inco data ");
  Serial.println(keepRunning);
  Serial.print("Board ");
  Serial.println(incomingHum);
  Serial.println("");

  delay(10);
}


void sendUpdated() {
  
  donneeAenvoyer.temp = temperature;
  donneeAenvoyer.hum = humidity;
  // Send message via ESP-NOW
  esp_err_t result1 = esp_now_send(broadcastAddress1, (uint8_t *)&donneeAenvoyer, sizeof(donneeAenvoyer));

  if (result1 == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.println("Error sending the data");
  }


  delay(100);
}