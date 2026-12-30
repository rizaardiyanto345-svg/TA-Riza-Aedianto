#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

void setup() {

  Serial.begin(115200);

  Wire.begin(21,22);      // SDA = GPIO21, SCL = GPIO22

  Serial.println("=================================");
  Serial.println("Praktikum Sensor VL53L0X");
  Serial.println("=================================");

  if (!lox.begin()) {
    Serial.println("Sensor VL53L0X tidak ditemukan!");
    while (1);
  }

  Serial.println("Sensor berhasil diinisialisasi.");
}

void loop() {

  VL53L0X_RangingMeasurementData_t measure;

  lox.rangingTest(&measure, false);

  if (measure.RangeStatus != 4) {

    Serial.print("Jarak : ");
    Serial.print(measure.RangeMilliMeter);
    Serial.println(" mm");

  } else {

    Serial.println("Objek di luar jangkauan");

  }

  delay(500);
}
