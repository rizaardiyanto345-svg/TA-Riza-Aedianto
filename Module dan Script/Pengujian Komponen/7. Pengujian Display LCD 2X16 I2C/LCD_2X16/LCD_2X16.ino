#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {

  Wire.begin(21, 22);      // SDA = GPIO21, SCL = GPIO22

  Serial.begin(115200);
  Serial.println("================================");
  Serial.println("   TRAINER KIT MEKATRONIKA IoT");
  Serial.println("================================");
  Serial.println("ESP32 sedang memulai...");
  Serial.println("LCD I2C sedang diinisialisasi...");

  lcd.init();
  lcd.backlight();

  lcd.setCursor(2, 0);
  lcd.print("TRAINER KIT");

  lcd.setCursor(0, 1);
  lcd.print("MEKATRONIKA IoT");

  Serial.println("LCD berhasil diinisialisasi");
  Serial.println("Tampilan LCD: TRAINER KIT");
  Serial.println("Tampilan LCD: MEKATRONIKA IoT");
  Serial.println("Sistem siap digunakan!");
  Serial.println("================================");
}

void loop() {
  Serial.println("Display 16x2 Berhasil Dihidupkan...");
  delay(2000);
}
