#include <SoftwareSerial.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// --- Pin Definitions ---
const int analogPin = A0;
#define ONE_WIRE_BUS 4 // DS18B20 DATA pin on GPIO4

// ESP-12F RX = GPIO12 (connects to SIM800L TX)
// ESP-12F TX = GPIO14 (connects to SIM800L RX)
SoftwareSerial sim800(12, 14);

// --- Settings ---
const String PHONE_NUMBER = "+91XXXXXXXXXX"; // Replace with recipient's number
const float ADC_MAX_VOLTAGE = 1.0;           // 1.0V max for bare ESP-12F A0 pin
const unsigned long SEND_INTERVAL = 15UL * 60UL * 1000UL; // 15 minutes in ms

// --- Voltage Divider Resistor Values (in Ohms) ---
const float R1 = 390000.0; 
const float R2 = 100000.0; 
const float DIVIDER_FACTOR = (R1 + R2) / R2;

// --- Sensor Setup ---
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

unsigned long lastSendTime = 0;

void setup() {
  Serial.begin(115200);
  sim800.begin(9600);
  sensors.begin();

  Serial.println("\nInitializing System...");
  delay(3000); // Allow SIM800L time to boot and register on network

  sendATCommand("AT", 1000);
  sendATCommand("AT+CSQ", 1000);
  sendATCommand("AT+CREG?", 1000);

  // Send initial reading right after boot
  readAndSendSensorData();
  lastSendTime = millis();
}

void loop() {
  if (millis() - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = millis();
    readAndSendSensorData();
  }

  while (sim800.available()) {
    Serial.write(sim800.read());
  }
  while (Serial.available()) {
    sim800.write(Serial.read());
  }
}

void readAndSendSensorData() {
  // 1. Read and average 10 samples to smooth out ESP8266 ADC noise
  long rawSum = 0;
  for (int i = 0; i < 10; i++) {
    rawSum += analogRead(analogPin);
    delay(5);
  }
  float rawAvg = rawSum / 10.0;

  // 2. Calculate actual 18650 Battery Voltage & Percentage
  float pinVoltage = rawAvg * (ADC_MAX_VOLTAGE / 1023.0);
  float batteryVoltage = pinVoltage * DIVIDER_FACTOR;
  int batteryPercent = constrain(mapFloat(batteryVoltage, 3.0, 4.2, 0, 100), 0, 100);

  // 3. Read DS18B20 Temperature
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);
  float tempF = sensors.getTempFByIndex(0);

  // 4. Format SMS Message
  String message = "Node Status Report:\n";

  if (tempC == DEVICE_DISCONNECTED_C) {
    message += "Temp: Sensor Error\n";
    Serial.println("Error: Could not read temperature data.");
  } else {
    message += "Temp: " + String(tempC, 2) + " C (" + String(tempF, 2) + " F)\n";
  }

  message += "Battery: " + String(batteryVoltage, 2) + " V (" + String(batteryPercent) + "%)";

  Serial.println("\n--- Sending Report ---");
  Serial.println(message);
  Serial.println("----------------------");

  // 5. Transmit SMS
  sendSMS(PHONE_NUMBER, message);
}

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void sendSMS(String number, String message) {
  Serial.println("Sending SMS...");
  sendATCommand("AT+CMGF=1", 1000);
  
  sim800.print("AT+CMGS=\"" + number + "\"\r");
  delay(1000);
  
  sim800.print(message);
  delay(500);
  
  sim800.write(26); // CTRL+Z to send
  delay(3000);
  
  while (sim800.available()) {
    Serial.write(sim800.read());
  }
  Serial.println("\nSMS command complete.");
}

void sendATCommand(String cmd, int waitMs) {
  sim800.println(cmd);
  delay(waitMs);
  while (sim800.available()) {
    Serial.write(sim800.read());
  }
}
