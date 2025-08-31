#include <SoftwareSerial.h> 
SoftwareSerial BTSerial(2, 3);

const int in1 = 4;
const int in2 = 5;
const int in3 = 6;
const int in4 = 7;
const int enA = 10;  // PWM pin for motor 1
const int enB = 9;   // PWM pin for motor 2
const int leftIRPin = 12;
const int rightIRPin = 13;
const int trigPin = 8;
const int echoPin = 11;
long distance = 0;
char command = ' ';  // Store last command
bool running = false;
int motorSpeed = 80;

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(leftIRPin, INPUT);
  pinMode(rightIRPin, INPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
  Serial.println("Enter AT Commands");
}

void loop() {
  if (BTSerial.available() > 0) {
    command = BTSerial.read();
    Serial.print("Command received: ");
    Serial.println(command);
    running = true;
  }

  if (running) {
    switch (command) {
      case 'A':
        runTable(table1);
        break;
      case 'B':
        runTable(table2);
        break;
      case 'U':
        uTurnFromTable1();
        break;
      case 'V':
        uTurnFromTable2();
        break;
    }
    running = false;
  }
}

void runTable(void (*tableFunc)()) {
  while (true) {
    monitorIR();
    triggerUltrasonic();
    (*tableFunc)();
    if (distance <= 50 || (BTSerial.available() > 0 && BTSerial.read() == 'S')) {
      stopVehicle();
      BTSerial.println("Stop Command received or distance limit reached");
      break;
    }
    delay(100);
  }
}

void triggerUltrasonic() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  distance = pulseIn(echoPin, HIGH) * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
}

void monitorIR() {
  int leftSensor = digitalRead(leftIRPin);
  int rightSensor = digitalRead(rightIRPin);
  if ((leftSensor == LOW) && (rightSensor == HIGH)) {
    avoidleft();
  } else if ((rightSensor == LOW) && (leftSensor == HIGH)) {
    avoidright();
  } else if ((leftSensor == LOW) && (rightSensor == LOW)) {
    avoidboth();
  }
}

void avoidleft() {
  stopVehicle();
  delay(1000);
  turnRight();
  delay(250);
  stopVehicle();
  delay(1000);
  moveForward();
  delay(500);
  stopVehicle();
  delay(1000);
  turnLeft();
  delay(250);
  stopVehicle();
  Serial.println("Avoided right obstacle");
}

void avoidright() {
  stopVehicle();
  delay(1000);
  turnLeft();
  delay(250);
  stopVehicle();
  delay(1000);
  moveForward();
  delay(250);
  stopVehicle();
  turnRight();
  delay(250);
  Serial.println("Avoided left obstacle");
}

void avoidboth() {
  stopVehicle();
  Serial.println("Stopped due to both IR sensors triggered");
}

void stopVehicle() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
}

void turnRight() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
}

void turnLeft() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
}

void moveForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enA, motorSpeed);
  analogWrite(enB, motorSpeed);
}

void uTurnFromTable1() {
  Serial.println("U-turn from Table 1");
  turnLeft();
  delay(600);
  stopVehicle();
  delay(1000);
  turnLeft();
  delay(600);
  stopVehicle();
  delay(1000);
  moveForward();
  delay(800);
  stopVehicle();
  delay(1000);
  turnRight();
  delay(600);
  stopVehicle();
  Serial.println("U-turn completed. Moving back to start...");

  triggerUltrasonic();
  
  while (distance > 50) {
    moveForward();
    delay(100);
    triggerUltrasonic();
    Serial.print("Current Distance: ");
    Serial.println(distance);
  }

  stopVehicle();
  Serial.println("reached to initial position");
}

void uTurnFromTable2() {
  Serial.println("U-turn from Table 2");
  turnRight();
  delay(600);
  stopVehicle();
  delay(1000);
  turnRight();
  delay(600);
  stopVehicle();
  delay(1000);
  moveForward();
  delay(800);
  stopVehicle();
  delay(1000);
  turnLeft();
  delay(600);
  stopVehicle();
  Serial.println("U-turn completed. Moving back to start...");

  triggerUltrasonic();
  
  while (distance > 50) {
    moveForward();
    delay(100);
    triggerUltrasonic();
    Serial.print("Current Distance: ");
    Serial.println(distance);
  }

  stopVehicle();
  Serial.println("reached to initial position");
}

void table1() {
  if (distance <= 50) {
    stopVehicle();
    delay(2000);
    turnRight();
    delay(600);
    stopVehicle();
    delay(2000);
    moveForward();
    delay(500);
    stopVehicle();
    Serial.println("Table 1 task completed");
  } else {
    moveForward();
  }
}
void table2() {
  if (distance <= 50) {
    stopVehicle();
    delay(2000);
    turnLeft();
    delay(750);
    stopVehicle();
    delay(2000);
    moveForward();
    delay(500);
    stopVehicle();
    Serial.println("Table 2 task completed");
  } else {
    moveForward();
  }
}