#include <Servo.h>

// PINS 
const int gasPin = A0;
const int flamePin = 10;
const int pirPin = A5;

const int trigPin = 13;
const int echoPin = 12;

const int buzzerPin = 5;
const int ledPin = 4;
const int laserPin = A4;
const int servoPin = 9;

const int enA = 3;
const int in1 = 2;
const int in2 = 7;
const int in3 = 8;
const int in4 = A1;
const int enB = 6;

Servo turret;

bool manualMode = false;   // AUTO by default
int speedVal = 138;

// SETUP 
void setup() {
  Serial.begin(9600);
  Serial.println("SENTRY ONLINE. Calibrating Sensors...");

  pinMode(gasPin, INPUT);
  pinMode(flamePin, INPUT);
  pinMode(pirPin, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(laserPin, OUTPUT);

  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  turret.attach(servoPin);
  turret.write(90);

  stopMotors();
  delay(5000); // 5 Seconds to allow PIR to stabilize
  Serial.println("SYSTEM READY. Commencing Patrol.");
}

// LOOP
void loop() {
  // BLUETOOTH
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 'M') { manualMode = true; stopMotors(); Serial.println("MANUAL OVERRIDE."); }
    else if (cmd == 'A') { manualMode = false; Serial.println("AUTONOMOUS MODE."); }

    // Manual movement
    if (manualMode) {
      if (cmd == 'F') moveForward();
      else if (cmd == 'B') moveBackward();
      else if (cmd == 'L') turnLeft();
      else if (cmd == 'R') turnRight();
      else if (cmd == 'S') stopMotors();
    }
  }

  // SENSORS (always active except ADAS in manual)
  int flameVal = digitalRead(flamePin);
  int gasVal = analogRead(gasPin);
  int motion = digitalRead(pirPin);

  // FIRE (Priority 1)
  if (flameVal == LOW) {
    Serial.println("HAZARD: FIRE DETECTED!");
    stopMotors();
    alertBlinkBeep(10);
    return; // Forces loop to restart immediately
  }

  // GAS (Priority 2)
  if (gasVal > 300) {
    Serial.println("HAZARD: GAS LEAK DETECTED!");
    alertBlinkBeep(5);
  }

  // MOTION (Priority 3)
  if (motion == HIGH) {
    Serial.println("SENTRY: THERMAL MOTION DETECTED!");
    stopMotors();
    investigateTarget();
  }

  // AUTO MODE ONLY (ADAS)
  if (!manualMode) {
    long distance = getDistance();

    if (distance > 0 && distance < 25) {
      stopMotors();
      avoidObstacle();
      return;
    }

    moveForward();
  }

  delay(50);
}

// --- CORE FUNCTIONS --- 

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH) * 0.034 / 2;
}

void investigateTarget() {
  digitalWrite(laserPin, HIGH);
  
  turret.write(45);
  delay(500);
  
  turret.write(135);
  delay(500);
  
  turret.write(90);
  
  digitalWrite(laserPin, LOW);
  delay(1000); // Wait 1 second so it doesn't get stuck in a loop if motion persists
}

void avoidObstacle() {
  Serial.println("--- EVASION PROTOCOL INITIATED ---");
  
  // 1. Settle Chassis
  moveBackward();
  delay(400);
  stopMotors();
  delay(300);

  // 2. Scan Left with stabilization
  turret.write(150);
  delay(700);
  long leftDist = getDistance();
  delay(50);
  leftDist = (leftDist + getDistance()) / 2;

  // 3. Scan Right with stabilization
  turret.write(30);
  delay(800);
  long rightDist = getDistance();
  delay(50);
  rightDist = (rightDist + getDistance()) / 2;

  // 4. Center Turret
  turret.write(90);
  delay(500);

  // 5. Decision Matrix (UPDATED FOR SLIPPERY FLOORS)
  if (leftDist < 30 && rightDist < 30) {
    Serial.println("DEAD END. Executing 180 Turn.");
    turnRight();
    delay(1200); // Increased time to force a full turnaround
  } 
  else if (leftDist >= rightDist) {
    Serial.println("Path Clear Left. Turning.");
    turnLeft();
    delay(850); // Increased time to clear the sound cone
  } 
  else {
    Serial.println("Path Clear Right. Turning.");
    turnRight();
    delay(850); // Increased time to clear the sound cone
  }

  stopMotors();
  delay(200);
}

// --- MOTOR CONTROLS --- 

void setSpeed(int speed) {
  analogWrite(enA, speed);
  analogWrite(enB, speed);
}

void moveForward() {
  setSpeed(speedVal);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward() {
  setSpeed(speedVal);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void turnLeft() {
  setSpeed(speedVal);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight() {
  setSpeed(speedVal);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

// --- ALERT PROTOCOL --- 

void alertBlinkBeep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);
    delay(200);
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    delay(200);
  }
}