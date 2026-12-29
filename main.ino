// L298N pins
const int ENA = 6;    // right speed
const int IN1 = 7;    // right motors
const int IN2 = 8;
const int IN3 = 9;    // left motors
const int IN4 = 10;
const int ENB = 11;   // left speed

// IR sensors
const int IR_LEFT  = 2;
const int IR_RIGHT = 4;

// ---- Settings ----
const int BLACK       = HIGH;  // HIGH = sensor gives 1 on black
const int RIGHT_SPEED = 200;
const int LEFT_SPEED  = 200;
const int TURN_SPEED  = 200;
const int TURN_TIME   = 50;   // ms to hold a turn

// Positive = forward, negative = backward
void drive(int rightSpeed, int leftSpeed) {
  digitalWrite(IN1, rightSpeed < 0);
  digitalWrite(IN2, rightSpeed > 0);
  digitalWrite(IN3, leftSpeed > 0);
  digitalWrite(IN4, leftSpeed < 0);
  analogWrite(ENA, abs(rightSpeed));
  analogWrite(ENB, abs(leftSpeed));
}
  
void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);
}

void loop() {
  bool left  = digitalRead(IR_LEFT)  == BLACK;
  bool right = digitalRead(IR_RIGHT) == BLACK;

  if (right && !left) {
    drive(0, TURN_SPEED);    // turn right
    delay(TURN_TIME);
  }
  else if (left && !right) {
    drive(TURN_SPEED, 0);    // turn left
    delay(TURN_TIME);
  }
  else {
    drive(RIGHT_SPEED, LEFT_SPEED);    // both white or both black: forward
  }
}