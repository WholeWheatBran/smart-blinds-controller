//NodeMCU 1.0 (ESP-12E Module)
/*
Process to set:
1. Draw blinds to fully closed and upwards position
2. Feed string into spool and clamp
3. Trigger - the blinds should go to open and slightly downwards
4. Feed opposing string into spool and clamp
5. Trigger to confirm operation
*/

#include <ESP8266WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>
#include <AccelStepper.h>
#include <EEPROM.h>

// --- WIFI & SINRIC PRO CREDENTIALS ---
#define WIFI_SSID         "ADD WIFI NAME HERE, KEEP QUOTES"
#define WIFI_PASS         "ADD WIFI PASSWORD HERE, KEEP QUOTES"
#define APP_KEY           "ADD SINRIC APP KEY, KEEP QUOTES"      
#define APP_SECRET        "ADD SINRIC APP SECRET, KEEP QUOTES"   
#define SWITCH_ID         "ADD SINRIC SWITCH ID, KEEP QUOTES"    

// --- STEPPER SETUP ---
const int IN1 = D1;
const int IN2 = D2;
const int IN3 = D3;
const int IN4 = D4;

// --- POSITION VARIABLES ---
long fullSteps = 30000;
long currentPosition = 0;
bool isMoving = false; // Lockout flag to prevent concurrent requests

AccelStepper myStepper(AccelStepper::FULL4WIRE, IN1, IN3, IN2, IN4);

void setup() {
  Serial.begin(115200);

  // Initialize EEPROM with enough space for a long integer (4 bytes)
  EEPROM.begin(16);
  
  // Retrieve saved position from memory address 0
  EEPROM.get(0, currentPosition);
  
  // Sanity check: If EEPROM is blank (first boot) or corrupted, reset to 0
  if (currentPosition < 0 || currentPosition > fullSteps) {
    currentPosition = 0;
    EEPROM.put(0, currentPosition);
    EEPROM.commit();
  }
  
  // Tell AccelStepper where it left off
  myStepper.setCurrentPosition(currentPosition);
  Serial.printf("\r\nRestored previous position: %ld\r\n", currentPosition);

  // Stepper config
  myStepper.setMaxSpeed(350.0);
  myStepper.setAcceleration(150.0);

  // Connect to Wi-Fi
  Serial.printf("Connecting to %s", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(250);
  }
  Serial.printf("\r\nConnected! IP: %s\r\n", WiFi.localIP().toString().c_str());

  // Setup Sinric Pro Device
  SinricProSwitch& mySwitch = SinricPro[SWITCH_ID];
  mySwitch.onPowerState(onPowerState);

  // Connect to Sinric Pro Cloud
  SinricPro.begin(APP_KEY, APP_SECRET);
}

void loop() {
  SinricPro.handle(); 
}

// --- SINRIC PRO CALLBACK ---
bool onPowerState(const String &deviceId, bool &state) {
  // 1. Check the lockout flag. If already moving, reject the incoming request.
  if (isMoving) {
    Serial.println("Motor is currently moving. Concurrent request ignored.");
    return false; // Tells Google Home the command failed/was blocked
  }

  // 2. Lock the system
  isMoving = true;
  Serial.printf("Device %s turned %s\r\n", deviceId.c_str(), state ? "on" : "off");

  if (state) {
    openDoor(); 
  } else {
    closeDoor(); 
  }
  
  // 3. Unlock the system
  isMoving = false;
  return true; 
}

// --- MOTOR CONTROL FUNCTIONS ---
void openDoor() {
  Serial.println("Stepping forward (Opening)...");
  myStepper.moveTo(fullSteps);
  myStepper.runToPosition(); // Blocks execution until finished
  
  savePosition();
  powerDownCoils();
}

void closeDoor() {
  Serial.println("Stepping backward (Closing)...");
  myStepper.moveTo(0);
  myStepper.runToPosition(); // Blocks execution until finished
  
  savePosition();
  powerDownCoils();
}

// Function to save the motor's exact position to flash memory
void savePosition() {
  long actualPosition = myStepper.currentPosition();
  EEPROM.put(0, actualPosition);
  EEPROM.commit(); // Physically writes the data to the flash chip
  Serial.printf("Position %ld saved to memory.\r\n", actualPosition);
}

void powerDownCoils() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
