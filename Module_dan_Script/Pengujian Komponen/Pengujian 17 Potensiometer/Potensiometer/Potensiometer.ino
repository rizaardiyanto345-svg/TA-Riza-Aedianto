#include <ESP32Servo.h>

#define POT_PIN     34      // Pin ADC Potensiometer
#define SERVO_PIN   13      // Pin Servo

Servo servo;

int nilaiPot;
int sudutServo;

void setup() {

  Serial.begin(115200);

  servo.attach(SERVO_PIN, 500, 2400);

  Serial.println("=================================");
  Serial.println("PENGUJIAN POTENSIOMETER");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
}

void loop() {

  // Membaca nilai potensiometer (0 - 4095)
  nilaiPot = analogRead(POT_PIN);

  // Mengubah nilai ADC menjadi sudut servo (0 - 180)
  sudutServo = map(nilaiPot, 0, 4095, 0, 180);

  // Menggerakkan servo
  servo.write(sudutServo);

  // Menampilkan hasil
  Serial.print("Nilai Potensiometer : ");
  Serial.print(nilaiPot);

  Serial.print(" | Sudut Servo : ");
  Serial.print(sudutServo);
  Serial.println(" Derajat");

  delay(50);
}
