#include <SoftwareSerial.h>

// ESP-12F RX = GPIO12 (connects to SIM800L TX)
// ESP-12F TX = GPIO14 (connects to SIM800L RX)
SoftwareSerial sim800(12, 14);

const String PHONE_NUMBER = "+91XXXXXXXXXX"; // Replace with recipient's number

void setup() {
  Serial.begin(115200);
  sim800.begin(9600); // Default baud rate for SIM800L

  Serial.println("\nInitializing SIM800L...");
  delay(3000); // Allow module time to boot and register on network

  sendATCommand("AT", 1000);          // Handshake check (expects OK)
  sendATCommand("AT+CSQ", 1000);      // Signal quality check
  sendATCommand("AT+CREG?", 1000);    // Network registration check (0,1 or 0,5 = registered)
  
  sendSMS(PHONE_NUMBER, "Hello from ESP-12F and SIM800L!");
}

void loop() {
  // Forward any incoming data from SIM800L to Serial Monitor
  while (sim800.available()) {
    Serial.write(sim800.read());
  }
  // Forward manual AT commands typed in Serial Monitor to SIM800L
  while (Serial.available()) {
    sim800.write(Serial.read());
  }
}

void sendSMS(String number, String message) {
  Serial.println("Sending SMS...");
  sendATCommand("AT+CMGF=1", 1000); // Set SMS mode to Text
  
  sim800.print("AT+CMGS=\"" + number + "\"\r");
  delay(1000);
  
  sim800.print(message);
  delay(500);
  
  sim800.write(26); // ASCII CTRL+Z to send the message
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
