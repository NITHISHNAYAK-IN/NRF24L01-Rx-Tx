#include <SPI.h>
#include <RF24.h>

// Use pins: CE = 8, CSN = 7
RF24 radio(8, 7);  // CE, CSN

// Define pipe address (must match receiver)
const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);

  // Initialize radio
  if (!radio.begin()) {
    Serial.println("nRF24L01 not detected. Check wiring!");
    while (1);
  }

  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);      // Use low power for stability
  radio.setDataRate(RF24_1MBPS);      // Set data rate (can be 250KBPS, 1MBPS, 2MBPS)
  radio.stopListening();              // Set module as transmitter

  Serial.println("Transmitter ready. Sending 'Hello'...");
}

void loop() {
  const char text[] = "Hello";
  bool ok = radio.write(&text, sizeof(text));

  if (ok) {
    Serial.println("Sent: Hello");
  } else {
    Serial.println("Send failed");
  }

  delay(1000);  // Send every 1 second
}
