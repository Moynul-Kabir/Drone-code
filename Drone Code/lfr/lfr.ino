// === Motor Control Pins ===
#define IN1 7
#define IN2 6
#define IN3 5
#define IN4 4
#define ENA 9
#define ENB 10

// === IR Sensor Pins ===
#define IR1 A0  // Far Left
#define IR2 A1
#define IR3 A2  // Center
#define IR4 A3
#define IR5 A4  // Far Right

const int baseSpeed = 80;
const unsigned long searchTimeout = 5000; // 5 seconds

bool searching = false;
unsigned long lostStartTime = 0;

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);
  pinMode(IR5, INPUT);
}

void loop() {
  // Read sensors (LOW = black line)
  int s1 = digitalRead(IR1);
  int s2 = digitalRead(IR2);
  int s3 = digitalRead(IR3);
  int s4 = digitalRead(IR4);
  int s5 = digitalRead(IR5);

  // If any sensor detects the line
  if (s1 == 0 || s2 == 0 || s3 == 0 || s4 == 0 || s5 == 0) {
    searching = false;  // reset search state
    lostStartTime = 0;  // reset timer

    // === Line Following Logic (prioritized) ===
    if (s3 == 0) {
      moveForward();
    } 
    else if (s2 == 0 || s1==0) {
      turnSlightLeft();
    } 
    else if (s4 == 0 || s5==0) {
      turnSlightRight();
    }
    // } else if (s1 == 0) {
    //   turnHardLeft();
    // } else if (s5 == 0) {
    //   turnHardRight();
    //  }
    else {
      stopMotors();  // fallback
    }
  }

  // If no sensor detects the line
  else {
    // Start rotation search
    if (!searching) {
      searching = true;
      lostStartTime = millis();
    }

    // If rotating for less than 5 seconds → keep rotating
    if (millis() - lostStartTime < searchTimeout) {
      rotateToFindLine();
    } else {
      stopMotors();  // Stop after 5 seconds
    }
  }
}

// === Movement Functions ===

void moveForward() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, baseSpeed+100);
}

void turnSlightLeft() {
  // digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  // digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, baseSpeed - 20);
  analogWrite(ENB, baseSpeed + 20);
}

void turnHardLeft() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, baseSpeed);
}

void turnSlightRight() {
  // digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  // digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, baseSpeed + 20);
  analogWrite(ENB, baseSpeed - 20);
}

void turnHardRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, baseSpeed);
}

void rotateToFindLine() {
  // Rotate in place slowly (right spin)
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);  // Left forward
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);   // Right backward
  analogWrite(ENA, baseSpeed - 10);
  analogWrite(ENB, baseSpeed - 10);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
