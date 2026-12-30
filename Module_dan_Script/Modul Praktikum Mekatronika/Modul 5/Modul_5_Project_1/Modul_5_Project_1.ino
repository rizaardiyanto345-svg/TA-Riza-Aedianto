//=====================================================
// Program Kontrol Servo dengan Bluetooth
// ESP32 DevKit V1
//=====================================================

//====================== Library ======================

#include <ESP32Servo.h>
#include <BluetoothSerial.h>

//====================== Objek ========================

Servo motor;
BluetoothSerial BT;

//===================== Variabel ======================

int posisi = 0;

//=====================================================
// Setup
//=====================================================

void setup() {

  Serial.begin(115200);

  BT.begin("ESP32 Yogi");

  motor.attach(19);

  Serial.println("====================================");
  Serial.println("Servo Sweeping Started");
  Serial.println("Displaying Position on Serial Monitor");
  Serial.println("====================================");

}

//=====================================================
// Loop
//=====================================================

void loop() {

  //====================================
  // Gerakkan servo dari 0° ke 180°
  //====================================

  for (posisi = 0; posisi <= 180; posisi++) {

    motor.write(posisi);

    Serial.printf("Posisi Sudut = %d°\n", posisi);
    BT.printf("Posisi Sudut = %d°\n", posisi);

    delay(15);

  }

  //====================================
  // Gerakkan servo dari 180° ke 0°
  //====================================

  for (posisi = 180; posisi >= 0; posisi--) {

    motor.write(posisi);

    Serial.printf("Posisi Sudut = %d°\n", posisi);
    BT.printf("Posisi Sudut = %d°\n", posisi);

    delay(15);

  }

}
