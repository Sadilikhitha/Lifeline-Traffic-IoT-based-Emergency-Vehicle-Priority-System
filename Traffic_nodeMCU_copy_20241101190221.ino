#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = "TLkAx-uVPUiBcNnwjd5rlTNMSz_RJ1f4";
char ssid[] = "Room@2G";
char pass[] = "Room@12345";

// Define relay pins
#define RELAY1 D1
#define RELAY2 D2
#define RELAY3 D3
#define RELAY4 D4

void setup() {
  // Initialize serial and Blynk
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);

  // Set relay pins as outputs and set them HIGH initially (off for active low)
  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);
  pinMode(RELAY4, OUTPUT);

  digitalWrite(RELAY1, HIGH); // Relay off
  digitalWrite(RELAY2, HIGH); // Relay off
  digitalWrite(RELAY3, HIGH); // Relay off
  digitalWrite(RELAY4, HIGH); // Relay off
}

// Function to turn relay off after 4 seconds and update the app button state
void turnOffRelay(int relayPin, int virtualPin) {
  delay(6000);                     // Wait 4 seconds
  digitalWrite(relayPin, HIGH);    // Turn relay off (active low)
  Blynk.virtualWrite(virtualPin, 0); // Update app button to off
  Serial.print("Relay on pin ");
  Serial.print(relayPin);
  Serial.println(" turned OFF after 4 seconds");
}

// Relay 1 control
BLYNK_WRITE(V1) {
  int state = param.asInt(); // Get button state from Blynk
  if (state == 1) {          // Button pressed
    Serial.println("Relay 1 turned ON");
    digitalWrite(RELAY1, LOW); // Turn relay on (active low)
    turnOffRelay(RELAY1, V1);
  }
}

// Relay 2 control
BLYNK_WRITE(V2) {
  int state = param.asInt();
  if (state == 1) {
    Serial.println("Relay 2 turned ON");
    digitalWrite(RELAY2, LOW); // Turn relay on (active low)
    turnOffRelay(RELAY2, V2);
  }
}

// Relay 3 control
BLYNK_WRITE(V3) {
  int state = param.asInt();
  if (state == 1) {
    Serial.println("Relay 3 turned ON");
    digitalWrite(RELAY3, LOW); // Turn relay on (active low)
    turnOffRelay(RELAY3, V3);
  }
}

// Relay 4 control
BLYNK_WRITE(V4) {
  int state = param.asInt();
  if (state == 1) {
    Serial.println("Relay 4 turned ON");
    digitalWrite(RELAY4, LOW); // Turn relay on (active low)
    turnOffRelay(RELAY4, V4);
  }
}

void loop() {
  Blynk.run();
}
