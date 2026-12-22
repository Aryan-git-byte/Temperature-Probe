// Blink code to test whether the ESP-12F is alive or not

const int ledPin = 2; 

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin, LOW);   // Turn the LED ON (active-low)
  delay(1000);                 // Wait for 1 second
  digitalWrite(ledPin, HIGH);  // Turn the LED OFF
  delay(1000);                 // Wait for 1 second
}