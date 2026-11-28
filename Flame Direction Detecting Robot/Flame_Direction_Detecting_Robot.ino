
const byte SEG[7] = {2, 3, 4, 5, 6, 7, 8};
const byte DIG[4] = {9, 10, 11, 12};

// L293D Motor Driver
const byte IN1 = 13;
const byte IN2 = A2;
const byte IN3 = A3;
const byte IN4 = A4;

// Flame Sensors
const byte FL_L = A0;
const byte FL_R = A1;

// Buzzer
const byte BUZZER = A5;

// =============================================
// MOTOR CALIBRATION
// =============================================

const bool LEFT_MOTOR_INVERT = false;
const bool RIGHT_MOTOR_INVERT = true;

// =============================================
// SENSOR SETTINGS
// =============================================

const bool FLAME_LOW_IS_STRONG = true;

const int NO_FLAME_RAW = 1023;
const int STRONG_RAW = 100;

const int SEE_PERCENT = 10;
const int MARGIN = 8;

// =============================================
// DISPLAY PATTERNS
// Common Anode: LOW = ON
// =============================================

const byte NUM[10] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66,
  0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

byte pat[4] = {0, 0, 0, 0};

// =============================================
// VARIABLES
// =============================================

int pL = 0;
int pR = 0;

int direction = 0;

unsigned long lastRead = 0;

const unsigned long READ_INTERVAL = 100;

// =============================================
// LEFT MOTOR CONTROL
// =============================================

void leftMotor(int speedValue) {

  if (LEFT_MOTOR_INVERT) {
    speedValue = -speedValue;
  }

  if (speedValue > 0) {

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

  }
  else if (speedValue < 0) {

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);

  }
  else {

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

  }
}

// =============================================
// RIGHT MOTOR CONTROL
// =============================================

void rightMotor(int speedValue) {

  if (RIGHT_MOTOR_INVERT) {
    speedValue = -speedValue;
  }

  if (speedValue > 0) {

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

  }
  else if (speedValue < 0) {

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

  }
  else {

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

  }
}

// =============================================
// ROBOT MOVEMENT
// =============================================

void moveForward() {

  leftMotor(1);
  rightMotor(1);
}

void moveBackward() {

  leftMotor(-1);
  rightMotor(-1);
}

void turnLeft() {

  leftMotor(-1);
  rightMotor(1);
}

void turnRight() {

  leftMotor(1);
  rightMotor(-1);
}

void stopRobot() {

  leftMotor(0);
  rightMotor(0);
}

// =============================================
// SENSOR READING
// =============================================

int toPercent(int raw) {

  int p;

  if (FLAME_LOW_IS_STRONG) {

    p = map(raw, NO_FLAME_RAW, STRONG_RAW, 0, 100);

  }
  else {

    p = map(raw, STRONG_RAW, NO_FLAME_RAW, 100, 0);

  }

  return constrain(p, 0, 100);
}

int readPercent(byte pin) {

  long sum = 0;

  for (byte i = 0; i < 4; i++) {

    sum += analogRead(pin);

  }

  return toPercent(sum / 4);
}

// =============================================
// DISPLAY MULTIPLEXING
// =============================================

void updateDisplay() {

  static byte pos = 0;
  static unsigned long t = 0;

  if (micros() - t < 2500) return;

  t = micros();

  // All digits OFF
  for (byte i = 0; i < 4; i++) {

    digitalWrite(DIG[i], LOW);

  }

  // Set segments
  for (byte i = 0; i < 7; i++) {

    digitalWrite(
      SEG[i],
      ((pat[pos] >> i) & 1) ? LOW : HIGH
    );

  }

  // Enable selected digit
  digitalWrite(DIG[pos], HIGH);

  pos = (pos + 1) % 4;
}

// =============================================
// DISPLAY DIRECTION
// =============================================

void showDirection(int dir) {

  pat[0] = NUM[0];
  pat[1] = NUM[0];
  pat[2] = NUM[0];
  pat[3] = NUM[dir];
}

// =============================================
// SETUP
// =============================================

void setup() {

  Serial.begin(9600);

  // Display
  for (byte i = 0; i < 7; i++) {

    pinMode(SEG[i], OUTPUT);
    digitalWrite(SEG[i], HIGH);

  }

  for (byte i = 0; i < 4; i++) {

    pinMode(DIG[i], OUTPUT);
    digitalWrite(DIG[i], LOW);

  }

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Flame sensors
  pinMode(FL_L, INPUT);
  pinMode(FL_R, INPUT);

  // Buzzer
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  stopRobot();

  showDirection(0);

  Serial.println("Flame Tracking Robot Started");
}

// =============================================
// MAIN LOOP
// =============================================

void loop() {

  updateDisplay();

  if (millis() - lastRead >= READ_INTERVAL) {

    lastRead = millis();

    // Read flame sensors
    pL = readPercent(FL_L);
    pR = readPercent(FL_R);

    bool leftDetected = (pL >= SEE_PERCENT);
    bool rightDetected = (pR >= SEE_PERCENT);

    // =================================
    // NO FLAME - FORWARD
    // =================================

    if (!leftDetected && !rightDetected) {

      direction = 0;

      moveForward();

      digitalWrite(BUZZER, LOW);

      Serial.println("No Flame - Moving Forward");
    }

    // =================================
    // LEFT FLAME
    // =================================

    else if (leftDetected && !rightDetected) {

      direction = 1;

      turnLeft();

      digitalWrite(BUZZER, HIGH);

      Serial.println("Flame LEFT - Turning Left");
    }

    // =================================
    // RIGHT FLAME
    // =================================

    else if (!leftDetected && rightDetected) {

      direction = 2;

      turnRight();

      digitalWrite(BUZZER, HIGH);

      Serial.println("Flame RIGHT - Turning Right");
    }

    // =================================
    // BOTH SENSORS DETECT FLAME
    // =================================

    else {

      if (pL > pR + MARGIN) {

        direction = 1;

        turnLeft();

        Serial.println("Flame LEFT - Turning Left");
      }

      else if (pR > pL + MARGIN) {

        direction = 2;

        turnRight();

        Serial.println("Flame RIGHT - Turning Right");
      }

      else {

        direction = 3;

        moveBackward();

        Serial.println("Flame FRONT - Moving Backward");
      }

      digitalWrite(BUZZER, HIGH);
    }

    // =================================
    // UPDATE DISPLAY
    // =================================

    showDirection(direction);

    // =================================
    // SERIAL MONITOR
    // =================================

    Serial.print("Left Intensity: ");
    Serial.print(pL);

    Serial.print("% | Right Intensity: ");
    Serial.print(pR);

    Serial.print("% | Direction: ");
    Serial.println(direction);
  }
}
