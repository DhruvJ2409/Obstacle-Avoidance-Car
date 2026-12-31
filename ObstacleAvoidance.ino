#include <Servo.h>

Servo myservo;

// Make the pin constants
const int TRIG = 12;
const int ECHO = 13;
const int rb = 8;
const int rf = 9;
const int lb = 10;
const int lf = 11;
const int ENA = 6;
const int ENB = 5; 
const int srvo = 3;

// These parameters can be adjusted based on choice and what feels the best
int obDistance = 20;
int NORMAL_SPEED = 160;
int TURN_SPEED = 200;
int TURN_DELAY = 1350;


// Set speed of both sides with a single command
void setSpeed(int leftSpeed, int rightSpeed) {
  analogWrite(ENA, rightSpeed);
  analogWrite(ENB, leftSpeed);
}


void forward() {
  digitalWrite(rf, HIGH);
  digitalWrite(lf, HIGH);
  digitalWrite(lb, LOW);
  digitalWrite(rb, LOW);
  setSpeed(NORMAL_SPEED, NORMAL_SPEED);
}

void backward() {
  digitalWrite(rf, LOW);
  digitalWrite(lf, LOW);
  digitalWrite(lb, HIGH);
  digitalWrite(rb, HIGH);
  setSpeed(NORMAL_SPEED, NORMAL_SPEED);
}

void right() {
  digitalWrite(rf, HIGH);
  digitalWrite(lf, LOW);
  digitalWrite(lb, HIGH);
  digitalWrite(rb, LOW);
  setSpeed(TURN_SPEED, TURN_SPEED);
}

void left() {
  digitalWrite(rf, LOW);
  digitalWrite(lf, HIGH);
  digitalWrite(lb, LOW);
  digitalWrite(rb, HIGH);
  setSpeed(TURN_SPEED, TURN_SPEED);
}

void stop() {
  setSpeed(0,0);
  digitalWrite(rf, LOW);
  digitalWrite(lf, LOW);
  digitalWrite(lb, LOW);
  digitalWrite(rb, LOW);
}


// Uses ultrasonic sensor to get the distance
int uSensor() {
  digitalWrite(TRIG, LOW);
  delay(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  delayMicroseconds(10);

  unsigned long duration = pulseIn(ECHO, HIGH, 30000);
  int distance = 0.0343 * duration / 2;
  if(distance==0) distance = 400;
  return distance;
}


// Turns the servo left and right and receives the distance and accordingly returns the turn direction
int srvoMechanics() {
  stop();
  delay(200);
  backward();
  delay(370);
  stop();
  myservo.write(5);         // Servo should be mounted facing forward (the sticker side in front)
  delay(300);               // 5° = left, 175° = right 
  int left_distance = uSensor();
  myservo.write(175);
  delay(400);
  int right_distance = uSensor();
  delay(500);
  myservo.write(90);
  delay(300);
  if (left_distance>=right_distance) return 1;    // 1 for left and 0 for right
  else return 0;
}



void setup() {
  Serial.begin(9600);
  pinMode(rb, OUTPUT);
  pinMode(rf, OUTPUT);
  pinMode(lb, OUTPUT);
  pinMode(lf, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  myservo.attach(srvo);
  myservo.write(90);
}



void loop() {
  int distance = uSensor();
  Serial.println(distance);
  if(distance<=obDistance) {
    int dir = srvoMechanics();
    if (dir==1) {
      left();
      delay(TURN_DELAY);
      stop();
    }
    else {
      right();
      delay(TURN_DELAY);
      stop();
    }
  }
  else forward();

  
  

}
