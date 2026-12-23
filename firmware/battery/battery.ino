const int analogPin = A0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int rawValue = analogRead(analogPin); // Returns 0 - 1023
  
  // Use 1.0 for a bare ESP-12F
  float maxVoltage = 1.0; 
  float voltage = rawValue * (maxVoltage / 1023.0);

  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  delay(500);
}
