// ============ MOTOR =============
#define ENA 5
#define IN1 8
#define IN2 9
#define ENB 6
#define IN3 10
#define IN4 11

// ============ ULTRASONIC =============
#define TRIG_F A0
#define ECHO_F A1
#define TRIG_R A4
#define ECHO_R A5
#define TRIG_L A2
#define ECHO_L A3

int distanceF, distanceL, distanceR;
int baseSpeed = 160;
int turnSpeed = 120;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_F, OUTPUT);
  pinMode(ECHO_F, INPUT);

  pinMode(TRIG_R, OUTPUT);
  pinMode(ECHO_R, INPUT);

  pinMode(TRIG_L, OUTPUT);
  pinMode(ECHO_L, INPUT);
}

void loop() {
  distanceF = getDistance(TRIG_F, ECHO_F); delay(50);
  distanceL = getDistance(TRIG_L, ECHO_L); delay(50);
  distanceR = getDistance(TRIG_R, ECHO_R); delay(50);

  if (distanceF > 30) {
    moveForward(); 
  } 
  else {
    stopMotors(); delay(150);

    if (distanceL > distanceR) {
      moveLeft(); delay(400);
    } 
    else if (distanceR > distanceL) {
      moveRight(); delay(400);
    } 
    else {
      moveLeft(); delay(400);
    }

    stopMotors();
  }
}

int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  int cm = duration * 0.034 / 2;

  return cm;
}

void moveForward() {
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, baseSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, baseSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveLeft() {
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, baseSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveRight() {
  analogWrite(ENA, baseSpeed);
  analogWrite(ENB, turnSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}