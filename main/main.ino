/*
  Mars Rover Simulator - Main Arduino
  TEJ3M Project

  Simulates a Mars rover with:
  - Soil moisture sensor (potentiometer)
  - Camera pan control (potentiometer)
  - Light intensity sensor (photoresistor)
  - RGB LED for status indication
  - Power button with debouncing
  - Data transmission button

  Note: LCD code is handled by a separate Arduino (see /lcd/lcd.ino)
*/

// ── Pin Definitions ──────────────────────────────────────────────
int rPin = 9;         // RGB LED - Red
int gPin = 10;        // RGB LED - Green
int bPin = 11;        // RGB LED - Blue

int rLedPin = 13;     // Power indicator LED (Red)
int gLedPin = 8;      // Soil moisture warning LED (Green)

int buzzerPin = 7;    // Buzzer

int potPin1 = A0;     // Soil moisture (simulated by potentiometer)
int potPin2 = A1;     // Camera pan (simulated by potentiometer)
int photoPin = A2;    // Light intensity (simulated by photoresistor)

int buttonPin1 = 12;  // Power button
int buttonPin2 = 4;   // Data transmission button

// ── Variables ────────────────────────────────────────────────────
int pot1;
int pot2;
int button2;
int photo;
bool on = false;  // Rover power state (starts OFF)

// Button debounce
int buttonState = 0;
int lastButtonState = 0;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// ── Setup ────────────────────────────────────────────────────────
void setup() {
  pinMode(rPin, OUTPUT);
  pinMode(gPin, OUTPUT);
  pinMode(bPin, OUTPUT);

  pinMode(rLedPin, OUTPUT);
  pinMode(gLedPin, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  pinMode(buttonPin1, INPUT);
  pinMode(buttonPin2, INPUT);

  Serial.begin(9600);
  Serial.println("Rover initialized. Press power button to start.");
}

// ── Main Loop ────────────────────────────────────────────────────
void loop() {
  readings();
  power();

  if (on) {
    digitalWrite(rLedPin, HIGH);

    // High light intensity warning
    if (photo > 800) {
      tone(buzzerPin, 440);
    } else {
      noTone(buzzerPin);
    }

    simulateSoilMoisture(pot1);
    controlCamera(pot2);
    handleDataTransmission(button2);

  } else {
    rgb(0, 0, 0);
    digitalWrite(rLedPin, LOW);
    digitalWrite(gLedPin, LOW);
    noTone(buzzerPin);
  }
}

// ── Sensor Readings ──────────────────────────────────────────────
void readings() {
  pot1    = analogRead(potPin1);
  pot2    = analogRead(potPin2);
  button2 = digitalRead(buttonPin2);
  photo   = analogRead(photoPin);
}

// ── Power Toggle (with debounce) ─────────────────────────────────
void power() {
  buttonState = digitalRead(buttonPin1);
  if (buttonState == LOW && lastButtonState == HIGH &&
      (millis() - lastDebounceTime) > debounceDelay) {
    on = !on;
    lastDebounceTime = millis();
    Serial.println(on ? "Rover ON" : "Rover OFF");
  }
  lastButtonState = buttonState;
}

// ── RGB LED Helper ───────────────────────────────────────────────
void rgb(int r, int g, int b) {
  analogWrite(rPin, r);
  analogWrite(gPin, g);
  analogWrite(bPin, b);
}

// ── Soil Moisture ────────────────────────────────────────────────
void simulateSoilMoisture(int potValue) {
  int moisture = map(potValue, 0, 1023, 0, 100);
  Serial.print("Soil Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  if (moisture < 30) {
    digitalWrite(gLedPin, HIGH);  // Low moisture warning
  } else {
    digitalWrite(gLedPin, LOW);
  }
}

// ── Camera Pan ───────────────────────────────────────────────────
void controlCamera(int potValue) {
  int cameraPan = map(potValue, 0, 1023, 0, 180);
  Serial.print("Camera Pan: ");
  Serial.print(cameraPan);
  Serial.println(" degrees");
}

// ── Data Transmission ────────────────────────────────────────────
void handleDataTransmission(int btnState) {
  if (btnState == LOW) {
    rgb(0, 0, 255);
    Serial.println("\nTransmitting data...");
    delay(5000);
    rgb(0, 255, 0);
    Serial.println("Data transmission complete!");
    delay(100);
  }
}
