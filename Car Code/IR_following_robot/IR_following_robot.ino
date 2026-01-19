// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <esp_task_wdt.h>
#include <math.h>

// Watchdog timer period in seconds
#define WDT_TIMEOUT 3


// PINS FOR THE WHEELS
// Right Front Motor
#define MF_PWMA 13
#define MF_AI1 14
#define MF_AI2 12
// Left Front Motor
#define MF_PWMB 25
#define MF_BI1 26
#define MF_BI2 27
// Right Rear Motor
#define MR_PWMA 15
#define MR_AI1 2
#define MR_AI2 4
// Left Rear Motor
#define MR_PWMB 5
#define MR_BI1 16
#define MR_BI2 17

//Pins of the IR sensor
const int pinOUT1 = 35;
const int pinOUT2 = 34;
const int pinOUT3 = 32;
const int pinOUT4 = 33;


//Keep running variable
int keepRunning = 1;
int prekeepRunning = 0;

// Delay for rotation and motion
int delayTrans = 50;
int delayRot = 100;


// Mac Address of the receiver
uint8_t broadcastAddress1[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

// Variable to be sent
int temperature = 0;
int humidity = 0;

// Define variables to store incoming data
int incomingTemp;
int incomingHum;

// Variable to store if sending data was successful
String success;

//Structure example to send data
//Must match the receiver structure
typedef struct struct_message {
  int temp;
  int hum;
} struct_message;

// Create a struct_message called donneeAenvoyer to hold data to send
struct_message donneeAenvoyer;

// Create a struct_message to hold incoming data
struct_message incomingReadings;

esp_now_peer_info_t peerInfo;

// Variables to hold IR sensor values
int IRvalue1 = 0;
int IRvalue2 = 0;
int IRvalue3 = 0;
int IRvalue4 = 0;

//Variable to hold the IR state for CASE
int ir1;
int ir2;
int ir3;
int ir4;
int totalIR = 0;

//  Incoming values from the controller
float angle;
bool staterc;
int rot_Direction;
int magnitude = 140;
int newPWM;
int PwmRf = 126;
int PwmLf = 113;
int PwmRr = 111;
int PwmLr = 119;

// Sin and Cosine values
float sinValue;
float cosValue;

// Define ESP-NOW timeout value
#define SIGNAL_TIMEOUT 500
// Last Receive time
unsigned long lastRecvTime = 0;

// Define PWM Motor Speed Variables
int rf_PWM = 0;  // Right Front Motor
int lf_PWM = 0;  // Left Front Motor
int rr_PWM = 0;  // Right Rear Motor
int lr_PWM = 0;  // Left Front Motor


// Variable for test time delay
int timeDelay = 1000;

// PWM Parameters for motor control
// PWM Frequency
const int mtrPWMFreq = 10000;
// PWM Resolution
const int mtrPWMResolution = 8;
// Define PWM channels for each motor
const int mtrRFpwmchannel = 4;
const int mtrLFpwmchannel = 5;
const int mtrRRpwmchannel = 6;
const int mtrLRpwmchannel = 7;



void irUpdate() {

  IRvalue1 = !digitalRead(pinOUT1);
  IRvalue2 = !digitalRead(pinOUT2);
  IRvalue3 = !digitalRead(pinOUT3);
  IRvalue4 = !digitalRead(pinOUT4);


if(!prekeepRunning ==keepRunning){
  Serial.println("keepRunning value");
  Serial.print(keepRunning);
  Serial.println("");
  prekeepRunning = keepRunning;
}
  //Update IR values for comparaison
  if (IRvalue1 == 1) {
    ir1 = 1000;
  } else {
    ir1 = 0;
  }
  if (IRvalue2 == 1) {
    ir2 = 100;
  } else {
    ir2 = 0;
  }
  if (IRvalue3 == 1) {
    ir3 = 10;
  } else {
    ir3 = 0;
  }
  if (IRvalue4 == 1) {
    ir4 = 1;
  } else {
    ir4 = 0;
  }
  totalIR = ir1 + ir2 + ir3 + ir4;
  // Serial.println(totalIR);

  /*
  Serial.print("Digital Reading=");
  Serial.print(IRvalue1);
  Serial.print(IRvalue2);
  Serial.print(IRvalue3);
  Serial.println(IRvalue4);
  Serial.println(totalIR);  
*/
  if (keepRunning == 1) {
    checkStatut();
    
  } else if (keepRunning == 2) {
    angle = 0;
    angle = angle - 0.7854;
    delayTrans = 1100;
    update_motor();
    stopMotor();

    temperature = 2;
    humidity = 0;
    delay(100);
    sendUpdated();
    keepRunning = 0;

    

  } else if (keepRunning == 3) {
    angle = 3.14159;
    angle = angle - 0.7854;
    delayTrans = 1100;
    update_motor();
    stopMotor();

    /*
    temperature = 3;
    humidity = 0;
    sendUpdated();
    */
    //keepRunning = 1;

    
  } else if (keepRunning == 4) {
    angle = 1.5708;
    angle = angle - 0.7854;
    delayTrans = 300;
    update_motor();
    keepRunning = 1;

    
  }
  delayTrans = 50;
  totalIR = 0;
}


void checkStatut() {
  /*
  IRvalue1 = !digitalRead(pinOUT1);
  IRvalue2 = !digitalRead(pinOUT2);
  IRvalue3 = !digitalRead(pinOUT3);
  IRvalue4 = !digitalRead(pinOUT4);
*/
  //irUpdate();

  switch (totalIR) {
    case 1111:
      stopMotor();
      temperature = 1;
      humidity = 0;
      
      keepRunning = 0;
      sendUpdated();
      //delay(500);
      //delayTrans = 200;
      //update_motor();
      //delayTrans = 50;
      // statements
      break;

    case 110:
      angle = 1.5708;
      angle = angle - 0.7854;
      delayTrans = 50;
      update_motor();
      // statements
      break;

    case 100:
      //angle = 1.8326;
      //angle = angle - 0.7854;
      rot_Direction = 1;
      delayRot = 25;
      rotate();

      //update_motor();
      // statements
      break;
    case 10:
      //angle = 1.309;
      //angle = angle - 0.7854;
      rot_Direction = -1;
      delayRot = 25;
      rotate();
      //update_motor();
      // statements
      break;
    case 1000:
      rot_Direction = 1;
      delayRot = 125;
      rotate();
      // statements
      break;
    case 1:
      rot_Direction = -1;
      delayRot = 125;
      rotate();
      // statements
      break;
    case 0:

      // statements
      break;
    default:
      stopMotor();
      // statements
      break;
  }
  //delay(100);
}


void setup() {

  // Set up Serial Monitor
  Serial.begin(115200);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // Register for a callback function that will be called when data is sent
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

  // Register for a callback function that will be called when data is received
  esp_now_register_recv_cb(OnDataRecv);

  //Define IR ppins as input led pins
  pinMode(pinOUT1, INPUT_PULLUP);
  pinMode(pinOUT2, INPUT_PULLUP);
  pinMode(pinOUT3, INPUT_PULLUP);
  pinMode(pinOUT4, INPUT_PULLUP);

  // Set all connections as outputs
  pinMode(MF_PWMA, OUTPUT);
  pinMode(MF_AI1, OUTPUT);
  pinMode(MF_AI2, OUTPUT);
  pinMode(MF_PWMB, OUTPUT);
  pinMode(MF_BI1, OUTPUT);
  pinMode(MF_BI2, OUTPUT);
  pinMode(MR_PWMA, OUTPUT);
  pinMode(MR_AI1, OUTPUT);
  pinMode(MR_AI2, OUTPUT);
  pinMode(MR_PWMB, OUTPUT);
  pinMode(MR_BI1, OUTPUT);
  pinMode(MR_BI2, OUTPUT);

  //Set up PWM channels with frequency and resolution
  ledcSetup(mtrRFpwmchannel, mtrPWMFreq, mtrPWMResolution);
  ledcSetup(mtrLFpwmchannel, mtrPWMFreq, mtrPWMResolution);
  ledcSetup(mtrRRpwmchannel, mtrPWMFreq, mtrPWMResolution);
  ledcSetup(mtrLRpwmchannel, mtrPWMFreq, mtrPWMResolution);

  // Attach channels to PWM output pins
  ledcAttachPin(MF_PWMA, mtrRFpwmchannel);
  ledcAttachPin(MF_PWMB, mtrLFpwmchannel);
  ledcAttachPin(MR_PWMA, mtrRRpwmchannel);
  ledcAttachPin(MR_PWMB, mtrLRpwmchannel);


  //DELAYYYYYYY
  delay(2500);
}

void loop() {
  irUpdate();
}
