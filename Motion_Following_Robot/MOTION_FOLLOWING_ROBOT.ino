// =====================================
// HUMAN DETECTION ROBOT with sensing time on LCD
// Arduino Nano + PIR + L293D + LED + 16x2 LCD (parallel, 4-bit)
// =====================================

#include <LiquidCrystal.h>

//                RS  E   D4  D5  D6  D7
LiquidCrystal lcd(7,  8,  9,  11, 12, 13);

#define pirPin 2
#define ledPin 3

// L293D motor inputs
int M1 = 4;   // left motor
int M2 = 5;
int M3 = 6;   // right motor
int M4 = 10;

unsigned long startTime = 0;
unsigned long lastLcd = 0;
bool wasHigh = false;
unsigned int shownTenths = 0;   // time in 0.1 s (42 = 4.2 s)

// =====================================
// LCD
// =====================================

void showStatus(bool motion) {
  lcd.setCursor(0, 0);
  if (motion) lcd.print("Human Detected  ");
  else        lcd.print("No Human        ");
}

void showTime() {
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(shownTenths / 10);
  lcd.print('.');
  lcd.print(shownTenths % 10);
  lcd.print(" s    ");
}

// =====================================
// MOTOR CONTROL
// =====================================

void moveForward() {
  digitalWrite(M1, HIGH); digitalWrite(M2, LOW);
  digitalWrite(M3, HIGH); digitalWrite(M4, LOW);
}

void stopRobot() {
  digitalWrite(M1, LOW); digitalWrite(M2, LOW);
  digitalWrite(M3, LOW); digitalWrite(M4, LOW);
}

// =====================================
// SETUP
// =====================================

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(M3, OUTPUT);
  pinMode(M4, OUTPUT);

  Serial.begin(9600);
  stopRobot();

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Human Detection");
  lcd.setCursor(0, 1);
  lcd.print("Robot Ready");
  delay(1500);
  lcd.clear();
  showStatus(false);
  showTime();

  Serial.println("Ready!");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {
  bool motion = (digitalRead(pirPin) == HIGH);

  if (motion && !wasHigh) {
    startTime = millis();                 // sensing started
    Serial.println("Human detected");
    showStatus(true);
  }

  if (motion) {
    shownTenths = (millis() - startTime) / 100;   // live time
    digitalWrite(ledPin, HIGH);                   // LED ON
    moveForward();
  }
  else {
    digitalWrite(ledPin, LOW);                    // LED OFF
    stopRobot();
    if (wasHigh) {                                // sensing just ended
      shownTenths = (millis() - startTime) / 100; // keep last time
      Serial.print("Sensed for ");
      Serial.print(shownTenths / 10.0);
      Serial.println(" s");
      showStatus(false);
      showTime();
    }
  }

  wasHigh = motion;

  // refresh the time on the LCD every 100 ms while a human is sensed
  if (motion && millis() - lastLcd >= 100) {
    lastLcd = millis();
    showTime();
  }
}