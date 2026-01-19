
void sendtoCam() {
  donneeAenvoyer.temp = temperature;
  donneeAenvoyer.hum = humidity;
  Serial.println(temperature);
  Serial.println("Sent to Cam");
  Serial.println("");
  // Send message via ESP-NOW
  esp_err_t result1 = esp_now_send(broadcastAddress1, (uint8_t *)&donneeAenvoyer, sizeof(donneeAenvoyer));
  /*
  if (result1 == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.println("Error sending the data");
  }
  */

  delay(50);
}

void sendtoWheels() {
  donneeAenvoyer.temp = temperature;
  donneeAenvoyer.hum = humidity;
  Serial.println(temperature);
  Serial.println("Sent to Wheels");
  Serial.println("");
  // Send message via ESP-NOW
  esp_err_t result2 = esp_now_send(broadcastAddress2, (uint8_t *)&donneeAenvoyer, sizeof(donneeAenvoyer));
/*
  if (result2 == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.println("Error sending the data");
  }
  */
  delay(50);
}


// Callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
  if (status == 0) {
    success = "Delivery Success";
  } else {
    success = "Delivery Fail";
  }
}

// Callback when data is received
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
  memcpy(&incomingReadings, incomingData, sizeof(incomingReadings));
  Serial.print("Bytes received: ");
  Serial.println(len);
  incTemp = incomingReadings.temp;
  incHum = incomingReadings.hum;


  Serial.println(incTemp);
  Serial.print("Board n");
  Serial.println(incHum);
  Serial.println("");

  checkPhase();
}
