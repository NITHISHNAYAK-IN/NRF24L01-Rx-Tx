#include <SPI.h>
#include <RF24.h>

// CE = 8, CSN = 7 (same pins as transmitter for consistency)
RF24 radio(8, 7);  // CE, CSN

const byte address[6] = "00001";  // Must match TX

void setup() {
  Serial.begin(9600);
  
  if (!radio.begin()) {
    Serial.println("nRF24L01 not responding. Check wiring!");
    while (1);
  }

  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_1MBPS);
  radio.startListening();  // Set as receiver

  Serial.println("Receiver ready.");
}

void loop() {
  if (radio.available()) {
    char text[32] = {0};  // Make sure buffer is cleared
    radio.read(&text, sizeof(text));
    Serial.print("Received: ");
    Serial.println(text);
  }
}
