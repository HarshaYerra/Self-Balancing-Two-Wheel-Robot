
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pin Definitions
#define ONE_WIRE_BUS 4
#define RELAY_PIN 23
#define SDA_PIN 21
#define SCL_PIN 22

// OLED Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Temperature Thresholds
#define TEMP_MAX 31.0        // Above this → Motor OFF
#define TEMP_MIN 23.0        // Below this → Motor ON
#define FAULT_DIFF 5.0       // Sensor disagreement fault threshold

// Objects
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Sensor Addresses (will be auto-detected)
DeviceAddress sensor1, sensor2;

// State tracking
bool motorRunning = false;
bool sensor1Fault = false;
bool sensor2Fault = false;
String faultMessage = "";

void setup() {
  Serial.begin(115200);

  // Relay setup - motor OFF at start
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  // OLED setup
  Wire.begin(SDA_PIN, SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);

  showStartupScreen();

  // Sensor setup
  sensors.begin();
  int deviceCount = sensors.getDeviceCount();
  Serial.print("Sensors found: ");
  Serial.println(deviceCount);

  if (deviceCount >= 1) sensors.getAddress(sensor1, 0);
  if (deviceCount >= 2) sensors.getAddress(sensor2, 1);

  sensors.setResolution(12);

  delay(2000);
}

void loop() {
  // Request temperatures
  sensors.requestTemperatures();

  // Read both sensors
  float temp1 = sensors.getTempC(sensor1);
  float temp2 = sensors.getTempC(sensor2);

  // Check sensor faults
  sensor1Fault = (temp1 == DEVICE_DISCONNECTED_C || temp1 < -10 || temp1 > 85);
  sensor2Fault = (temp2 == DEVICE_DISCONNECTED_C || temp2 < -10 || temp2 > 85);

  float usedTemp = 0;
  faultMessage = "";

  // Determine which temperature to use
  if (!sensor1Fault && !sensor2Fault) {
    // Both sensors working
    float diff = abs(temp1 - temp2);
    if (diff > FAULT_DIFF) {
      // Sensors disagree - use higher for safety
      usedTemp = max(temp1, temp2);
      faultMessage = "WARN: Sensor Mismatch";
    } else {
      // Average both
      usedTemp = (temp1 + temp2) / 2.0;
    }
  } else if (!sensor1Fault && sensor2Fault) {
    usedTemp = temp1;
    faultMessage = "WARN: S2 Fault";
  } else if (sensor1Fault && !sensor2Fault) {
    usedTemp = temp2;
    faultMessage = "WARN: S1 Fault";
  } else {
    // Both sensors failed - cut motor immediately
    faultMessage = "FAULT: Both Sensors!";
    motorOFF();
    updateDisplay(0, 0, usedTemp, true);
    delay(1000);
    return;
  }

  // Motor control with hysteresis (no jerking between 23-31C)
  if (usedTemp > TEMP_MAX) {
    motorOFF();
  } else if (usedTemp < TEMP_MIN) {
    motorON();
  }
  // Between 23-31C → keep current state (hysteresis zone, no change)

  // Update display
  updateDisplay(temp1, temp2, usedTemp, false);

  // Serial monitor output
  Serial.print("T1: "); Serial.print(temp1);
  Serial.print(" | T2: "); Serial.print(temp2);
  Serial.print(" | Used: "); Serial.print(usedTemp);
  Serial.print(" | Motor: "); Serial.println(motorRunning ? "ON" : "OFF");

  delay(1000);
}

// ─── Motor Control ───────────────────────────────────────────
void motorON() {
  if (!motorRunning) {
    digitalWrite(RELAY_PIN, LOW);
    motorRunning = true;
    Serial.println("Motor turned ON");
  }
}

void motorOFF() {
  if (motorRunning) {
    digitalWrite(RELAY_PIN, HIGH);
    motorRunning = false;
    Serial.println("Motor turned OFF");
  }
}

// ─── Display ─────────────────────────────────────────────────
void updateDisplay(float t1, float t2, float used, bool bothFault) {
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(10, 0);
  display.println("Temp Monitor System");
  display.drawLine(0, 9, 127, 9, WHITE);

  if (bothFault) {
    display.setTextSize(1);
    display.setCursor(15, 20);
    display.println("!! CRITICAL FAULT !!");
    display.setCursor(10, 35);
    display.println("Both Sensors Failed");
    display.setCursor(20, 50);
    display.println("Motor CUT OFF");
    display.display();
    return;
  }

  // Sensor readings
  display.setTextSize(1);
  display.setCursor(0, 12);
  display.print("S1: ");
  if (sensor1Fault) display.print("FAULT");
  else { display.print(t1, 1); display.print(" C"); }

  display.setCursor(0, 22);
  display.print("S2: ");
  if (sensor2Fault) display.print("FAULT");
  else { display.print(t2, 1); display.print(" C"); }

  // Used temperature (big)
  display.setCursor(0, 34);
  display.print("Temp: ");
  display.setTextSize(2);
  display.setCursor(40, 30);
  display.print(used, 1);
  display.setTextSize(1);
  display.print(" C");

  // Motor status
  display.setCursor(0, 50);
  display.print("Motor: ");
  if (motorRunning) {
    display.print("RUNNING");
  } else {
    display.print("OFF");
  }

  // Fault message if any
  if (faultMessage != "") {
    display.setCursor(0, 57);
    display.setTextSize(1);
    display.print(faultMessage);
  }

  display.display();
}

void showStartupScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(10, 10);
  display.println("Fault Tolerant");
  display.setCursor(15, 22);
  display.println("Temp Monitor");
  display.setCursor(20, 34);
  display.println("Motor Protection");
  display.setCursor(30, 48);
  display.println("Initializing...");
  display.display();
}
