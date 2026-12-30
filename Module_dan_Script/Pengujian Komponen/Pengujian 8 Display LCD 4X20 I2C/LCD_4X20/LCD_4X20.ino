#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Alamat I2C LCD (0x27 atau 0x3F)
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {

  Serial.begin(115200);
  delay(500);

  Wire.begin(21, 22);      // SDA = GPIO21, SCL = GPIO22

  lcd.init();
  lcd.backlight();

  lcd.setCursor(4, 1);
  lcd.print("TRAINER KIT");

  lcd.setCursor(2, 2);
  lcd.print("MEKATRONIKA IoT");

  Serial.println("================================");
  Serial.println("Display 20x4 Berhasil Dihidupkan ...");
  Serial.println("TRAINER KIT");
  Serial.println("MEKATRONIKA IoT");
  Serial.println("Sistem siap digunakan.");
  Serial.println("================================");
}

void loop() {

  Serial.println("Display 20x4 Berhasil Dihidupkan ...");
  delay(2000);

}
