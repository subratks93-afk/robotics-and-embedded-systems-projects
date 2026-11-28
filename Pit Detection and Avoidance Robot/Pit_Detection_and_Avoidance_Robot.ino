#define irLeft   2    // Left IR sensor
#define irCenter 8    // Center IR sensor
#define irRight  3    // Right IR sensor

int M1 = 4;   // Left motor
int M2 = 5;
int M3 = 6;   // Right motor
int M4 = 7;

void setup() {
  pinMode(irLeft, INPUT);
  pinMode(irCenter, INPUT);
  pinMode(irRight, INPUT);
  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(M3, OUTPUT);
  pinMode(M4, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool pitLeft   = (digitalRead(irLeft)   == HIGH);
  bool pitCenter = (digitalRead(irCenter) == HIGH);
  bool pitRight  = (digitalRead(irRight)  == HIGH);

  if (pitCenter || (pitLeft && pitRight)) {
    // Pit straight ahead (or on both sides): stop, reverse, then turn away
    stopRobot();
    delay(200);
    moveBackward();
    delay(400);
    if (pitRight && !pitLeft) {
      spinLeft();
    } else {
      spinRight();
    }
    delay(400);
    stopRobot();
  }
  else if (pitLeft) {
    // Pit on the left -> turn right
    turnRight();
  }
  else if (pitRight) {
    // Pit on the right -> turn left
    turnLeft();
  }
  else {
    // Floor everywhere -> move forward
    moveForward();
  }

  delay(100);
}

void moveForward() {
  digitalWrite(M1, HIGH); digitalWrite(M2, LOW);
  digitalWrite(M3, HIGH); digitalWrite(M4, LOW);
}

void moveBackward() {
  digitalWrite(M1, LOW);  digitalWrite(M2, HIGH);
  digitalWrite(M3, LOW);  digitalWrite(M4, HIGH);
}

void turnLeft() {          // left wheel stops, right wheel forward
  digitalWrite(M1, LOW);  digitalWrite(M2, LOW);
  digitalWrite(M3, HIGH); digitalWrite(M4, LOW);
}

void turnRight() {         // right wheel stops, left wheel forward
  digitalWrite(M1, HIGH); digitalWrite(M2, LOW);
  digitalWrite(M3, LOW);  digitalWrite(M4, LOW);
}

void spinLeft() {          // left wheel back, right wheel forward
  digitalWrite(M1, LOW);  digitalWrite(M2, HIGH);
  digitalWrite(M3, HIGH); digitalWrite(M4, LOW);
}

void spinRight() {         // left wheel forward, right wheel back
  digitalWrite(M1, HIGH); digitalWrite(M2, LOW);
  digitalWrite(M3, LOW);  digitalWrite(M4, HIGH);
}

void stopRobot() {
  digitalWrite(M1, LOW); digitalWrite(M2, LOW);
  digitalWrite(M3, LOW); digitalWrite(M4, LOW);
}