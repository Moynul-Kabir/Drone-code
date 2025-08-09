#include <L298N.h>

// === Motor Pins ===
#define ENA 9   // Right motor speed
#define IN1 6   // Right motor direction
#define IN2 7

#define ENB 10  // Left motor speed
#define IN3 4   // Left motor direction
#define IN4 5

// === IR Sensor Pins ===
#define IR1 A0  // Far Left
#define IR2 A1
#define IR3 A2  // Center
#define IR4 A3
#define IR5 A4  // Far Right

const int baseSpeed = 80;
const unsigned long searchTimeout = 10000;

bool searching = false;
unsigned long lostStartTime = 0;

// === Motor Objects ===
L298N rightMotor(ENA, IN1, IN2);
L298N leftMotor(ENB, IN3, IN4);

void setup() {
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);
  pinMode(IR4, INPUT);
  pinMode(IR5, INPUT);
}

void loop() {
  int s1 = digitalRead(IR1);
  int s2 = digitalRead(IR2);
  int s3 = digitalRead(IR3);
  int s4 = digitalRead(IR4);
  int s5 = digitalRead(IR5);

  if (s1 == 0 || s2 == 0 || s3 == 0 || s4 == 0 || s5 == 0) {
    searching = false;
    lostStartTime = 0;

    if (s3 == 0) {
      moveForward();
    } 
    else if (s2 == 0 || s1 == 0) {
      turnSlightLeft();
    } 
    else if (s4 == 0 || s5 == 0) {
      turnSlightRight();
    } 
    else {
      stopMotors();
    }
  } 
  else {
    if (!searching) {
      searching = true;
      lostStartTime = millis();
    }

    if (millis() - lostStartTime < searchTimeout) {
      rotateToFindLine();
    } else {
      stopMotors();
    }
  }
}

// === Movement Functions ===

void moveForward() {
  rightMotor.setSpeed(baseSpeed);
  leftMotor.setSpeed(baseSpeed);
  rightMotor.forward();
  leftMotor.forward();
}

void turnSlightLeft() {
  rightMotor.setSpeed(baseSpeed + 20);
  leftMotor.setSpeed(baseSpeed - 20);
  rightMotor.forward();
  leftMotor.forward();
}

void turnHardLeft() {
  rightMotor.setSpeed(baseSpeed);
  leftMotor.setSpeed(baseSpeed);
  rightMotor.backward();
  leftMotor.forward();
}

void turnSlightRight() {
  rightMotor.setSpeed(baseSpeed - 20);
  leftMotor.setSpeed(baseSpeed + 20);
  rightMotor.forward();
  leftMotor.forward();
}

void turnHardRight() {
  rightMotor.setSpeed(baseSpeed);
  leftMotor.setSpeed(baseSpeed);
  rightMotor.forward();
  leftMotor.backward();
}

// 🔁 Updated searching behavior: rotate left to find line
void rotateToFindLine() {
  rightMotor.setSpeed(baseSpeed);
  leftMotor.setSpeed(0);  // Keep left motor stopped
  rightMotor.forward();   // Right motor moves forward to rotate left
  leftMotor.stop();
}

void stopMotors() {
  rightMotor.stop();
  leftMotor.stop();
}
