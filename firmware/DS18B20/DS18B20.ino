#include <OneWire.h>
#include <DallasTemperature.h>

// Connect DS18B20 DATA pin to GPIO4 on the ESP-12F
#define ONE_WIRE_BUS 4

// Setup a OneWire instance and pass it to DallasTemperature
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\nInitializing DS18B20...");

  sensors.begin();
}

void loop() {
  // Send command to all devices on the bus to perform a temperature conversion
  sensors.requestTemperatures();

  // Read temperature from the first sensor (index 0)
  float tempC = sensors.getTempCByIndex(0);
  float tempF = sensors.getTempFByIndex(0);

  // Check if reading failed (-127.00 indicates a wiring or pull-up issue)
  if (tempC == DEVICE_DISCONNECTED_C) {
    Serial.println("Error: Could not read temperature data. Check wiring and pull-up resistor.");
  } else {
    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.print(" °C  |  ");
    Serial.print(tempF);
    Serial.println(" °F");
  }

  delay(2000);
}
