// Automatic Parking Robot - ESP32 + 16x2 parallel LCD (4-bit mode)
#include <LiquidCrystal.h>

//                RS  E   D4  D5  D6  D7
LiquidCrystal lcd(13, 14, 33, 2, 21, 22);

// ---------- Pins ----------
const uint8_t IR_PIN   = 34;
const uint8_t IR2_PIN  = 35;

const uint8_t TRIG_PIN = 18;
const uint8_t ECHO_PIN = 19;

const uint8_t IN1 = 25;
const uint8_t IN2 = 26;
const uint8_t IN3 = 27;
const uint8_t IN4 = 32;

// ---------- Settings ----------
const int IR_LINE_LEVEL  = HIGH;   // sensor on GPIO 34: level on black
const int IR2_LINE_LEVEL = HIGH;   // sensor on GPIO 35: level on black

const int SLOW_CM = 35;
const int PARK_CM = 20;

const unsigned long MEASURE_MS = 60;
const unsigned long LCD_MS = 300;

const unsigned long CREEP_PERIOD_MS = 40;
const unsigned long CREEP_ON_MS = 14;

// ---------- Variables ----------
enum State { DRIVE, CREEP, PARKED };
State state = DRIVE;
State shownState = (State)255;

int distanceCm = 999;
bool lineSeen = false;
bool parkingStarted = false;
uint8_t nearCount = 0;

unsigned long lastMeasure = 0;
unsigned long lastLcd = 0;

// ---------- Distance Measurement ----------
int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long us = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (us == 0) return 999;
  return (int)(us / 58);
}

// ---------- Motor Control ----------
void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// ---------- LCD ----------
void updateLcd() {
  // line 1: distance and line status
  lcd.setCursor(0, 0);
  if (distanceCm >= 999) lcd.print("Dist: --- cm ");
  else {
    lcd.print("Dist: ");
    lcd.print(distanceCm);
    lcd.print(" cm   ");
  }
  lcd.setCursor(13, 0);
  lcd.print(lineSeen ? "L" : "-");

  // line 2: state (rewritten only when it changes)
  if (shownState != state) {
    shownState = state;
    lcd.setCursor(0, 1);
    if (state == DRIVE)       lcd.print("Driving         ");
    else if (state == CREEP)  lcd.print("Parking slow    ");
    else                      lcd.print("PARKED!         ");
  }
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT);
  pinMode(IR2_PIN, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Auto Parking");
  lcd.setCursor(0, 1);
  lcd.print("Robot Ready");

  Serial.println("Automatic Parking Robot Ready");
  delay(1500);
  lcd.clear();
}

// ---------- Main Loop ----------
void loop() {
  unsigned long now = millis();

  // Read sensors every 60 ms
  if (state != PARKED && now - lastMeasure >= MEASURE_MS) {
    lastMeasure = now;

    if (parkingStarted) stopMotors();   // motors off while measuring (less noise)
    distanceCm = readDistanceCm();

    lineSeen = (digitalRead(IR_PIN)  == IR_LINE_LEVEL) ||
               (digitalRead(IR2_PIN) == IR2_LINE_LEVEL);

    // Once the parking line is seen, slow mode stays on
    if (lineSeen && !parkingStarted) {
      parkingStarted = true;
      Serial.println("Parking line detected! Slow mode.");
    }

    // Count consecutive close readings
    if (distanceCm <= PARK_CM) {
      if (nearCount < 2) nearCount++;
    } else if (distanceCm < 999) {
      nearCount = 0;                    // "no echo" (999) is ignored, not counted as far
    }

    Serial.print("Distance: "); Serial.print(distanceCm);
    Serial.print(" cm | Line: "); Serial.print(lineSeen ? "YES" : "NO");
    Serial.print(" | Parking Started: "); Serial.print(parkingStarted ? "YES" : "NO");
    Serial.print(" | IR1: "); Serial.print(digitalRead(IR_PIN));
    Serial.print(" IR2: ");   Serial.println(digitalRead(IR2_PIN));
  }

  // ---------- STATE CONTROL ----------
  if (state != PARKED) {
    if (parkingStarted && nearCount >= 2) {   // park only after line is seen
      state = PARKED;
      stopMotors();
      Serial.println("PARKED!");
    }
    else if (parkingStarted) state = CREEP;
    else                     state = DRIVE;
  }

  // ---------- MOVEMENT ----------
  switch (state) {
    case DRIVE:
      moveForward();
      break;
    case CREEP:
      if ((now % CREEP_PERIOD_MS) < CREEP_ON_MS) moveForward();
      else                                       stopMotors();
      break;
    case PARKED:
      stopMotors();
      break;
  }

  // ---------- LCD (slow, so it doesn't disturb the creep) ----------
  if (now - lastLcd >= LCD_MS || shownState != state) {
    lastLcd = now;
    updateLcd();
  }
}