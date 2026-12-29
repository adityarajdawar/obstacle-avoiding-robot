/*
  Obstacle Avoiding Robot
  Arduino Uno + HC-SR04 on an SG90 servo + L298N + 2 BO motors

  Drive forward. If something is closer than 20 cm: stop, back up a bit, look right, look left,
  and turn to the side with more space.

  Test with the wheels in the air first!
*/

#include <Servo.h>

// ---------- Pins ----------
const int TRIG_PIN = 7;
const int ECHO_PIN = 4;
const int SERVO_PIN = 3;

// The Servo library switches off PWM on pins 9 and 10. So the two speed pins have to be 5 and 6,
// and 9 and 10 are only used as normal HIGH/LOW pins.
const int ENA = 5;   // left motor speed (PWM)
const int IN1 = 8;
const int IN2 = 9;
const int ENB = 6;   // right motor speed (PWM)
const int IN3 = 10;
const int IN4 = 11;

// ---------- Things to tune ----------
const int STOP_DISTANCE = 20;   // cm
const int DRIVE_SPEED = 130;    // 0-255. Slow is better, the robot needs some space to stop
const int TURN_SPEED = 140;
const int BACK_TIME = 300;      // ms
const int TURN_TIME = 400;      // ms, should be about 90 degrees. Depends on floor and battery!
const int TURN_BACK_TIME = 800; // ms, about 180 degrees, used when both sides are blocked

const int LOOK_CENTER = 90;     // servo angles. Not looking straight? Change this by a few degrees
const int LOOK_RIGHT = 20;      // not 0 and 180, cheap SG90s hit their end stop there and buzz
const int LOOK_LEFT = 160;
const int SERVO_WAIT = 400;     // ms, the servo needs time to get there

const unsigned long ECHO_TIMEOUT = 25000;  // microseconds, about 4 m. The sensor can't see further anyway
const int FAR_AWAY = 400;                  // cm, what we use when there is no echo at all

Servo scanServo;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  drive(0, 0);

  Serial.begin(9600);
  scanServo.attach(SERVO_PIN);
  scanServo.write(LOOK_CENTER);
  delay(2000);  // time to put it on the floor
}

void loop() {
  int front = getDistance();
  Serial.print("front: ");
  Serial.println(front);

  if (front > STOP_DISTANCE) {
    drive(DRIVE_SPEED, DRIVE_SPEED);
  } else {
    avoidObstacle();
  }
  delay(50);  // let the old echo die before the next ping
}

void avoidObstacle() {
  drive(0, 0);
  delay(200);
  drive(-DRIVE_SPEED, -DRIVE_SPEED);  // a bit back, so there is room to turn
  delay(BACK_TIME);
  drive(0, 0);

  int right = lookAt(LOOK_RIGHT);
  int left = lookAt(LOOK_LEFT);
  scanServo.write(LOOK_CENTER);
  delay(SERVO_WAIT);

  Serial.print("left: ");
  Serial.print(left);
  Serial.print("  right: ");
  Serial.println(right);

  if (left <= STOP_DISTANCE && right <= STOP_DISTANCE) {
    // Dead end, turn around
    drive(TURN_SPEED, -TURN_SPEED);
    delay(TURN_BACK_TIME);
  } else if (left > right) {
    drive(-TURN_SPEED, TURN_SPEED);   // turn left
    delay(TURN_TIME);
  } else {
    drive(TURN_SPEED, -TURN_SPEED);   // turn right
    delay(TURN_TIME);
  }
  drive(0, 0);
  delay(200);
  // back to loop(), which checks the front again before it drives
}

// Turn the sensor, wait until it's there, measure
int lookAt(int angle) {
  scanServo.write(angle);
  delay(SERVO_WAIT);
  return getDistance();
}

// Distance in cm
int getDistance() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);  // 10 us pulse = "send a ping"
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT);
    if (duration > 0) {
      return duration * 0.034 / 2;  // sound goes 0.034 cm per us, and there and back, so divide by 2
    }
    delay(30);  // 0 = no echo came back. Try again
  }
  // Three times nothing: usually really free. Can also be a wall at an angle or a curtain, see README
  return FAR_AWAY;
}

// Speed for both wheels, -255 to 255. Negative = backwards
void drive(int left, int right) {
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, right);
}

void setMotor(int enPin, int inA, int inB, int speed) {
  digitalWrite(inA, speed > 0 ? HIGH : LOW);
  digitalWrite(inB, speed < 0 ? HIGH : LOW);
  analogWrite(enPin, abs(speed));
}
