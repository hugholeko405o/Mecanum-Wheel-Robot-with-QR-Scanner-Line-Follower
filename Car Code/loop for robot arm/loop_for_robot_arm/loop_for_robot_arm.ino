#include <ESP32Servo.h>
#include <esp_now.h>
#include <WiFi.h>


// THE MAC Address of receiver
uint8_t broadcastAddress1[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
uint8_t broadcastAddress2[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

// Define variables to store BME280 readings to be sent
int temperature = 0;
int humidity = 0;

// Define variables to store incoming readings
int incTemp;
int incHum;

// Variable to store if sending data was successful
String success;

//Structure example to send data
//Must match the receiver structure
typedef struct struct_message {
  int temp;
  int hum;
} struct_message;

// Create a struct_message called donneeAenvoyer to hold sensor readings
struct_message donneeAenvoyer;
// Create a struct_message to hold incoming sensor readings
struct_message incomingReadings;

esp_now_peer_info_t peerInfo;

// create servo object to control a servo
Servo myservo1;
Servo myservo2;
Servo myservo3;

int lineCounter = 0;
//Pin for the servoMotors
int servoPin1 = 18;  // GPIO pin used to connect the servo control (digital out)
int servoPin2 = 16;
int servoPin3 = 17;

int ADC_Max = 4096;

//Previous Servo position
int pos1 = 11;
int pos2 = 41;
int pos3 = 6;

//Desired Servo position
int newPos1 = 11;
int newPos2 = 41;
int newPos3 = 6;


int turn = 0;
//Variable containing phase
int phase = 0;
int loaded = 0;
//value to know which place have been checked
int placeTocheck = 1;

int currentLine = 0;
int bookPlace = 0;



void setup() {
  Serial.begin(115200);
  // Allow allocation of all timers
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myservo1.setPeriodHertz(50);  // Standard 50hz servo
  myservo2.setPeriodHertz(50);  // Standard 50hz servo
  myservo3.setPeriodHertz(50);  // Standard 50hz servo

  myservo1.attach(servoPin1, 600, 2000);
  myservo2.attach(servoPin2, 600, 2000);
  myservo3.attach(servoPin3, 600, 2200);
  delay(500);
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(OnDataSent);

  // Register peer

  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  memcpy(peerInfo.peer_addr, broadcastAddress1, 6);
  // Add peer
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  memcpy(peerInfo.peer_addr, broadcastAddress2, 6);
  // Add peer
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  // Register for a callback function that will be called when data is received
  esp_now_register_recv_cb(OnDataRecv);
  //delay(200);
  movetoStart();
}

void loop() {
  // put your main code here, to run repeatedly:
  

  
}
