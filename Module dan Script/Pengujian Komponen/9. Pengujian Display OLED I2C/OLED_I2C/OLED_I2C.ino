#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {

  Serial.begin(115200);
  delay(500);

  Wire.begin(21, 22);      // SDA = GPIO21, SCL = GPIO22

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak terdeteksi!");
    while(true);
  }

  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(8,0);
  display.println("TRAINER");

  display.setCursor(20,18);
  display.println("KIT");

  display.display();

  Serial.println("================================");
  Serial.println("OLED 128x32 Berhasil Dihidupkan ...");
  Serial.println("TRAINER");
  Serial.println("KIT");
  Serial.println("Sistem OLED siap digunakan.");
  Serial.println("================================");
}

void loop() {

  Serial.println("OLED 128x32 Berhasil Dihidupkan ...");
  delay(2000);

}
