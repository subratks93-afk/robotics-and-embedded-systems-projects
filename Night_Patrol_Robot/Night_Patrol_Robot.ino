
// ---------- Pins ----------
const uint8_t LDR_PIN    = 11;
const uint8_t PIR_PIN    = 2;
const uint8_t BUZZER_PIN = 3;
const uint8_t LED_PIN    = 4;

const uint8_t IN1 = 7;    // L293D pin 2
const uint8_t IN2 = 8;    // L293D pin 7
const uint8_t IN3 = 9;    // L293D pin 10
const uint8_t IN4 = 10;   // L293D pin 15

// ---------- Settings (tune these) ----------
// The robot patrols when the LDR module reads this level.
// Most modules give HIGH in the dark and LOW in light.
// If your robot patrols in light instead of dark, change HIGH to LOW.
const int PATROL_LEVEL = HIGH;

const unsigned long FORWARD_MS   = 1500;  // drive time per leg
const unsigned long SETTLE_MS    = 3500;  // let the PIR calm down after moving
const unsigned long SCAN_MS      = 2500;  // listen for people while standing still
const unsigned long TURN_MS      = 400;   // turn time
const unsigned long ALARM_MIN_MS = 4000;  // minimum alarm duration

// ---------- State ----------
enum State { PARKED, FORWARD, SETTLE, SCAN, TURN, ALARM };
State state = PARKED;
unsigned long stateStart = 0;
unsigned long alarmStart = 0;
bool turnRight = true;

void enter(State s) { state = s; stateStart = millis(); }

// ---------- Motors ----------
void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void turnRightNow() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void turnLeftNow() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);

  pinMode(LDR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  stopMotors();
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Serial.println(F("Night Patrol Robot ready."));
}

// ---------- Main loop ----------
void loop() {
  unsigned long now = millis();

  // 1) Light check
  bool patrolNow = (digitalRead(LDR_PIN) == PATROL_LEVEL);
  digitalWrite(LED_PIN, patrolNow ? HIGH : LOW);   // headlights

  if (!patrolNow) {                                // not dark: stop everything
    stopMotors();
    digitalWrite(BUZZER_PIN, LOW);
    if (state != PARKED) { enter(PARKED); Serial.println(F("Stopped (not dark).")); }
    delay(50);
    return;
  }
  if (state == PARKED) { enter(FORWARD); Serial.println(F("Dark - patrol started.")); }

  // 2) Motion check
  bool motion = (digitalRead(PIR_PIN) == HIGH);
  if (motion && state != ALARM) {
    alarmStart = now;
    Serial.println(F("PERSON DETECTED!"));
    enter(ALARM);
  }

  // 3) Patrol state machine
  switch (state) {
    case FORWARD:
      moveForward();
      if (now - stateStart >= FORWARD_MS) { stopMotors(); enter(SETTLE); }
      break;

    case SETTLE:                       // ignore PIR while it reacts to our movement
      stopMotors();
      if (now - stateStart >= SETTLE_MS) enter(SCAN);
      break;

    case SCAN:                         // standing still: PIR is trustworthy
      stopMotors();
      if (motion) {
        alarmStart = now;
        Serial.println(F("PERSON DETECTED!"));
        enter(ALARM);
      } else if (now - stateStart >= SCAN_MS) {
        enter(TURN);
      }
      break;

    case TURN:
      if (turnRight) turnRightNow(); else turnLeftNow();
      if (now - stateStart >= TURN_MS) {
        stopMotors();
        turnRight = !turnRight;        // alternate left and right
        enter(FORWARD);
      }
      break;

    case ALARM:
      stopMotors();
      digitalWrite(BUZZER_PIN, (now / 200) % 2);   // beep-beep
      if (motion) alarmStart = now;                // person still there: keep alarming
      if (now - alarmStart >= ALARM_MIN_MS) {
        digitalWrite(BUZZER_PIN, LOW);
        Serial.println(F("Clear - resuming patrol."));
        enter(TURN);
      }
      break;

    default: break;
  }

  if (state != ALARM) digitalWrite(BUZZER_PIN, LOW);
  delay(50);
}