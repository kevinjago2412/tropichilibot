#include "BluetoothSerial.h"
#include <ESP32Servo.h>

const int m1A = 12;
const int m1B = 14;
const int m2A = 13;
const int m2B = 15;
const int m3A = 16;
const int m3B = 18;
const int m4A = 17;
const int m4B = 19;

const int servoPin = 4;

BluetoothSerial ESP_BT;
Servo myServo;

int incoming;
const int LED_BUILTIN = 2;

// Variabel servo
int currentPos = 115;  // posisi awal (default)
int targetPos = 115;   // posisi tujuan
int minPos = 90;
int maxPos = 115;

void setup() {
  Serial.begin(115200);
  ESP_BT.begin("MECA");
  Serial.println("Bluetooth Device is Ready to Pair");

  pinMode(LED_BUILTIN, OUTPUT);

  // Attach servo
  myServo.attach(servoPin);
  myServo.write(currentPos);

  // Setup PWM motor
  ledcAttach(m1A, 12000, 8);
  ledcAttach(m2A, 12000, 8);
  ledcAttach(m3A, 12000, 8);
  ledcAttach(m4A, 12000, 8);

  pinMode(m1B, OUTPUT);
  pinMode(m2B, OUTPUT);
  pinMode(m3B, OUTPUT);
  pinMode(m4B, OUTPUT);

  motor1STOP();
  motor2STOP();
  motor3STOP();
  motor4STOP();

  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  if (ESP_BT.available()) {
    incoming = ESP_BT.read();
    ESP_BT.flush();
    Serial.print("Received: ");
    Serial.println(incoming);

    // ==== SERVO CONTROL ====
    if (incoming == 3) {
      targetPos = minPos;  // servo ke 90°
    }

    if (incoming == 4) {
      targetPos = maxPos;  // servo ke 115°
    }

    // ==== MOTOR CONTROL ====
    if (incoming == 2) {  // STOP
      digitalWrite(LED_BUILTIN, LOW);
      motor1STOP();
      motor2STOP();
      motor3STOP();
      motor4STOP();
    }

    if (incoming == 11) {  // UP
      motor1CW();
      motor2CW();
      motor3CW();
      motor4CW();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 13) {  // DOWN
      motor1CCW();
      motor2CCW();
      motor3CCW();
      motor4CCW();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 12) {  // LEFT
      motor1CCW();
      motor2CW();
      motor3CW();
      motor4CCW();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 14) {  // RIGHT
      motor1CW();
      motor2CCW();
      motor3CCW();
      motor4CW();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 15) {  // PUTAR KIRI
      motor1CW();
      motor2CW();
      motor3CCW();
      motor4CCW();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 20) {  // PUTAR KANAN
      motor1CCW();
      motor2CCW();
      motor3CW();
      motor4CW();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 16) {  // LEFT_UP
      motor2CW();
      motor3CW();
      motor1STOP();
      motor4STOP();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 17) {  // RIGHT_UP
      motor1CW();
      motor4CW();
      motor2STOP();
      motor3STOP();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 19) {  // LEFT_DOWN
      motor1CCW();
      motor4CCW();
      motor2STOP();
      motor3STOP();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }

    if (incoming == 18) {  // RIGHT_DOWN
      motor2CCW();
      motor3CCW();
      motor1STOP();
      motor4STOP();
      digitalWrite(LED_BUILTIN, HIGH);
      incoming = 2;
    }
  }

  // ==== Gerakkan servo secara halus ====
  if (currentPos < targetPos) {
    currentPos++;
    myServo.write(currentPos);
    delay(15);
  } else if (currentPos > targetPos) {
    currentPos--;
    myServo.write(currentPos);
    delay(15);
  }

  delay(10);
}

// ==== MOTOR FUNCTIONS ====
void motor1CW() {
  ledcWrite(m1A, 255);
  digitalWrite(m1B, LOW);
}
void motor2CW() {
  ledcWrite(m2A, 255);
  digitalWrite(m2B, LOW);
}
void motor3CW() {
  ledcWrite(m3A, 255);
  digitalWrite(m3B, LOW);
}
void motor4CW() {
  ledcWrite(m4A, 255);
  digitalWrite(m4B, LOW);
}

void motor1CCW() {
  ledcWrite(m1A, 255);
  digitalWrite(m1B, HIGH);
}
void motor2CCW() {
  ledcWrite(m2A, 255);
  digitalWrite(m2B, HIGH);
}
void motor3CCW() {
  ledcWrite(m3A, 255);
  digitalWrite(m3B, HIGH);
}
void motor4CCW() {
  ledcWrite(m4A, 255);
  digitalWrite(m4B, HIGH);
}

void motor1STOP() {
  ledcWrite(m1A, 0);
  digitalWrite(m1B, LOW);
}
void motor2STOP() {
  ledcWrite(m2A, 0);
  digitalWrite(m2B, LOW);
}
void motor3STOP() {
  ledcWrite(m3A, 0);
  digitalWrite(m3B, LOW);
}
void motor4STOP() {
  ledcWrite(m4A, 0);
  digitalWrite(m4B, LOW);
}
