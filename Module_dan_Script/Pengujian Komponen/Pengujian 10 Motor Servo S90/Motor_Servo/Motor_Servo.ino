#include <ESP32Servo.h>

Servo servo;

#define SERVO_PIN 13

void setup() {

  Serial.begin(115200);

  servo.attach(SERVO_PIN, 500, 2400);

  Serial.println("=================================");
  Serial.println("PENGUJIAN MOTOR SERVO SG90");
  Serial.println("=================================");
}

void loop() {

  // Servo bergerak dari 0° ke 180°
  Serial.println("Servo Bergerak 0° -> 180°");

  for (int sudut = 0; sudut <= 180; sudut++) {

    servo.write(sudut);
    delay(20);          // Kecepatan gerakan servo
  }

  delay(2000);          // Berhenti 2 detik di posisi 180°

  // Servo bergerak dari 180° kembali ke 0°
  Serial.println("Servo Bergerak 180° -> 0°");

  for (int sudut = 180; sudut >= 0; sudut--) {

    servo.write(sudut);
    delay(20);          // Kecepatan gerakan servo
  }

  delay(2000);          // Berhenti 2 detik di posisi 0°
}
