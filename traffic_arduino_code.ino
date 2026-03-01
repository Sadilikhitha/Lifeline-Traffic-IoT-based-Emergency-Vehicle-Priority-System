const int lane1_red = 2;
const int lane1_yellow = 3;
const int lane1_green = 4;
const int lane2_red = 5;
const int lane2_yellow = 6;
const int lane2_green = 7;
const int lane3_red = 8;
const int lane3_yellow =9;
const int lane3_green = 10;
const int lane4_red = 11;
const int lane4_yellow = 12;
const int lane4_green = 13;

// Define input pins for ambulance detection
const int ambulance_lane1 = A0;
const int ambulance_lane2 = A1;
const int ambulance_lane3 = A2;
const int ambulance_lane4 = A3;

// Time durations in milliseconds
const int greenTime = 5000;
const int yellowTime = 2000;
const int redTime = 5000;

void setup() {
  // Initialize all LED pins as output
  pinMode(0,OUTPUT);
  digitalWrite(1,LOW);
  pinMode(lane1_red, OUTPUT);
  pinMode(lane1_yellow, OUTPUT);
  pinMode(lane1_green, OUTPUT);
  pinMode(lane2_red, OUTPUT);
  pinMode(lane2_yellow, OUTPUT);
  pinMode(lane2_green, OUTPUT);
  pinMode(lane3_red, OUTPUT);
  pinMode(lane3_yellow, OUTPUT);
  pinMode(lane3_green, OUTPUT);
  pinMode(lane4_red, OUTPUT);
  pinMode(lane4_yellow, OUTPUT);
  pinMode(lane4_green, OUTPUT);

  // Initialize all ambulance detection pins as input with pull-up resistors
  pinMode(ambulance_lane1, INPUT_PULLUP);
  pinMode(ambulance_lane2, INPUT_PULLUP);
  pinMode(ambulance_lane3, INPUT_PULLUP);
  pinMode(ambulance_lane4, INPUT_PULLUP);
}

void loop() {
  // Check for ambulance (low means ambulance detected)
  if (digitalRead(ambulance_lane1) == LOW) {
    giveWayToAmbulance(1);
  } else if (digitalRead(ambulance_lane2) == LOW) {
    giveWayToAmbulance(2);
  } else if (digitalRead(ambulance_lane3) == LOW) {
    giveWayToAmbulance(3);
  } else if (digitalRead(ambulance_lane4) == LOW) {
    giveWayToAmbulance(4);
  } else {
    // Regular traffic light sequence
    // Lane 1 green, Lane 2 red, Lane 3 red, Lane 4 red
    digitalWrite(lane1_green, HIGH);
    digitalWrite(lane2_red, HIGH);
    digitalWrite(lane3_red, HIGH);
    digitalWrite(lane4_red, HIGH);
    delay(greenTime);
    
    // Check for ambulance during delay
    delay(100);
    checkAmbulance();

    // Lane 1 yellow
    digitalWrite(lane1_green, LOW);
    digitalWrite(lane1_yellow, HIGH);
    delay(yellowTime);
    
    // Check for ambulance during delay
    delay(100);
    checkAmbulance();

    // Lane 1 red, Lane 2 green
    digitalWrite(lane1_yellow, LOW);
    digitalWrite(lane1_red, HIGH);
    digitalWrite(lane2_red, LOW);
    digitalWrite(lane2_green, HIGH);
    delay(greenTime);
    
    // Check for ambulance during delay
    delay(100);
    checkAmbulance();

    // Lane 2 yellow
    digitalWrite(lane2_green, LOW);
    digitalWrite(lane2_yellow, HIGH);
    delay(yellowTime);
    
    // Check for ambulance during delay
    
    delay(100);
    checkAmbulance();

    // Lane 2 red, Lane 3 green
    digitalWrite(lane2_yellow, LOW);
    digitalWrite(lane2_red, HIGH);
    digitalWrite(lane3_red, LOW);
    digitalWrite(lane3_green, HIGH);
    delay(greenTime);
    
    // Check for ambulance during delay
    
    delay(100);
    checkAmbulance();

    // Lane 3 yellow
    digitalWrite(lane3_green, LOW);
    digitalWrite(lane3_yellow, HIGH);
    delay(yellowTime);
    
    // Check for ambulance during delay
    delay(100);
    checkAmbulance();

    // Lane 3 red, Lane 4 green
    digitalWrite(lane3_yellow, LOW);
    digitalWrite(lane3_red, HIGH);
    digitalWrite(lane4_red, LOW);
    digitalWrite(lane4_green, HIGH);
    delay(greenTime);
    
    delay(100);// Check for ambulance during delay
    checkAmbulance();

    // Lane 4 yellow
    digitalWrite(lane4_green, LOW);
    digitalWrite(lane4_yellow, HIGH);
    delay(yellowTime);
    
    // Check for ambulance during delay
    delay(100);
    checkAmbulance();

    // Lane 4 red, back to Lane 1 green
    digitalWrite(lane4_yellow, LOW);
    digitalWrite(lane4_red, HIGH);
    digitalWrite(lane1_red, LOW);
  }
}

void checkAmbulance() {
  // If an ambulance is detected during the regular sequence, break the loop
  if (digitalRead(ambulance_lane1) == LOW) {
    giveWayToAmbulance(1);
  } else if (digitalRead(ambulance_lane2) == LOW) {
    giveWayToAmbulance(2);
  } else if (digitalRead(ambulance_lane3) == LOW) {
    giveWayToAmbulance(3);
  } else if (digitalRead(ambulance_lane4) == LOW) {
    giveWayToAmbulance(4);
  }
}

void giveWayToAmbulance(int lane) {
  // Turn all lights red
  digitalWrite(lane1_red, HIGH);
  digitalWrite(lane1_yellow, LOW);
  digitalWrite(lane1_green, LOW);
  digitalWrite(lane2_red, HIGH);
  digitalWrite(lane2_yellow, LOW);
  digitalWrite(lane2_green, LOW);
  digitalWrite(lane3_red, HIGH);
  digitalWrite(lane3_yellow, LOW);
  digitalWrite(lane3_green, LOW);
  digitalWrite(lane4_red, HIGH);
  digitalWrite(lane4_yellow, LOW);
  digitalWrite(lane4_green, LOW);

  // Turn the green light on for the detected lane
  if (lane == 1) {
    digitalWrite(lane1_green, HIGH);
    digitalWrite(lane1_red, LOW);
  } else if (lane == 2) {
    digitalWrite(lane2_green, HIGH);
    digitalWrite(lane2_red, LOW);
  } else if (lane == 3) {
    digitalWrite(lane3_green, HIGH);
    digitalWrite(lane3_red, LOW);
  } else if (lane == 4) {
    digitalWrite(lane4_green, HIGH);
    digitalWrite(lane4_red, LOW);
  }

  // Wait for 5 seconds to give way to the ambulance
  unsigned long startTime = millis();
  while (millis() - startTime < greenTime) {
    // Check if the ambulance signal is still active
    if (digitalRead(ambulance_lane1) == LOW || digitalRead(ambulance_lane2) == LOW || digitalRead(ambulance_lane3) == LOW || digitalRead(ambulance_lane4) == LOW) {
      startTime = millis(); // Reset the timer if the ambulance is still detected
    }
  }

  // Turn the green light off for the detected lane
  if (lane == 1) {
    digitalWrite(lane1_green, LOW);
    digitalWrite(lane1_red, HIGH);
  } else if (lane == 2) {
    digitalWrite(lane2_green, LOW);
    digitalWrite(lane2_red, HIGH);
  } else if (lane == 3) {
    digitalWrite(lane3_green, LOW);
    digitalWrite(lane3_red, HIGH);
  } else if (lane == 4) {
    digitalWrite(lane4_green, LOW);
    digitalWrite(lane4_red, HIGH);
  }
}