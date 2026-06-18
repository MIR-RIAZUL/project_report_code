#include <Servo.h>

// ==========================================
// SIMPLE 5 SENSOR LINE FOLLOWER
// Arduino UNO + L298N
// ==========================================

// ---------- SENSORS ----------
#define L2 A0
#define L1 A1
#define C  A2
#define R1 A3
#define R2 A4

#define TRIG_PIN 12
#define ECHO_PIN 13

const int obstacleDistance = 15;

// ---------- MOTOR DRIVER ----------
#define ENA 5
#define IN1 8
#define IN2 9

#define ENB 6
#define IN3 10
#define IN4 11

// ---------- SERVO ----------
Servo myServo;

int servoUp = 90;
int servoDown = 20;

bool servoTriggered = false;

// ---------- SPEED ----------
int forwardSpeed = 120;
int turnSpeed = 100;
int slowSpeed = 80;

// ---------- FUNCTION DECLARATIONS ----------
long getDistance();
void forward();
void slightLeft();
void hardLeft();
void slightRight();
void hardRight();
void stopMotor();

// ==========================================
// SETUP
// ==========================================
void setup()
{
  pinMode(L2, INPUT);
  pinMode(L1, INPUT);
  pinMode(C, INPUT);
  pinMode(R1, INPUT);
  pinMode(R2, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.begin(9600);

  // Servo setup
  myServo.attach(3);
  myServo.write(servoUp);
}

// ==========================================
// LOOP
// ==========================================
void loop()
{
  long distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  // RESET FLAG WHEN CLEAR PATH
  if(distance > obstacleDistance)
  {
    servoTriggered = false;
  }

  // OBSTACLE DETECTION
  if(distance > 0 && distance <= obstacleDistance)
  {
    Serial.println("OBSTACLE DETECTED");

    stopMotor();

    if(!servoTriggered)
    {
      servoTriggered = true;

      myServo.write(servoDown);
      delay(3000);

      myServo.write(servoUp);
      delay(500);
    }

    delay(10000);
    return;
  }

  // ---------- LINE SENSOR ----------
  int l2 = digitalRead(L2);
  int l1 = digitalRead(L1);
  int c  = digitalRead(C);
  int r1 = digitalRead(R1);
  int r2 = digitalRead(R2);

  Serial.print("L2:"); Serial.print(l2);
  Serial.print(" L1:"); Serial.print(l1);
  Serial.print(" C:"); Serial.print(c);
  Serial.print(" R1:"); Serial.print(r1);
  Serial.print(" R2:"); Serial.println(r2);

  // ---------- LOGIC ----------
  if(l2==0 && l1==0 && c==0 && r1==0 && r2==0)
  {
    stopMotor();
  }
  else if(l2==1 && l1==1 && c==0 && r1==1 && r2==1)
  {
    forward();
  }
  else if(l2==0 && l1==0 && c==1 && r1==0 && r2==0)
  {
    stopMotor();
  }
  else if(l2==1 && l1==0)
  {
    slightLeft();
  }
  else if(r1==0)
  {
    slightRight();
  }
  else if(r2==0)
  {
    hardRight();
  }
  else if(l2==0)
  {
    hardLeft();
  }
  else
  {
    stopMotor();
  }

  delay(50);
}

// ==========================================
// ULTRASONIC FUNCTION
// ==========================================
long getDistance()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if(duration == 0)
    return 999;

  long distance = duration * 0.034 / 2;

  return distance;
}

// ==========================================
// MOTOR FUNCTIONS
// ==========================================
void forward()
{
  analogWrite(ENA, forwardSpeed);
  analogWrite(ENB, forwardSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void slightLeft()
{
  analogWrite(ENA, forwardSpeed);
  analogWrite(ENB, forwardSpeed + 10);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void slightRight()
{
  analogWrite(ENA, forwardSpeed + 10);
  analogWrite(ENB, forwardSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void hardLeft()
{
  analogWrite(ENA, forwardSpeed);
  analogWrite(ENB, forwardSpeed + 30);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void hardRight()
{
  analogWrite(ENA, forwardSpeed + 30);
  analogWrite(ENB, forwardSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void stopMotor()
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}