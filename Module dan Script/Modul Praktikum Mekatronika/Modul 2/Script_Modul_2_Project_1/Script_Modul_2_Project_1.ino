//=====================================================
// Program Potensiometer Mengontrol LED, Buzzer,
// dan Menampilkan Data pada LCD I2C
// ESP32 DevKit V1
//=====================================================

#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Deklarasi pin
const int LED_PIN        = 2;
const int BUZZER_PIN     = 32;
const int POTENSIO_PIN   = 4;

// Variabel
int nilaiPotensio = 0;
int nilaiLED = 0;
int nilaiBuzzer = 0;

void setup() {

  Serial.begin(115200);

  Serial.println("Memulai Program...");
  Serial.println();

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(POTENSIO_PIN, INPUT);

  // Inisialisasi LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Modul 2");

  lcd.setCursor(0, 1);
  lcd.print("Potensiometer");

  delay(2000);

  lcd.clear();
}

void loop() {

  // Membaca nilai potensiometer
  nilaiPotensio = analogRead(POTENSIO_PIN);

  // Mengubah nilai ADC menjadi PWM
  nilaiLED = map(nilaiPotensio, 0, 4095, 0, 255);
  nilaiBuzzer = map(nilaiPotensio, 0, 4095, 0, 63);

  // Menampilkan data pada Serial Monitor
  Serial.printf("Nilai Potensiometer = %d\n", nilaiPotensio);
  Serial.printf("Nilai LED           = %d\n", nilaiLED);
  Serial.printf("Nilai Buzzer        = %d\n", nilaiBuzzer);

  // Mengontrol LED dan buzzer
  analogWrite(LED_PIN, nilaiLED);
  analogWrite(BUZZER_PIN, nilaiBuzzer);

  // Menampilkan data pada LCD
  lcd.setCursor(0, 0);
  lcd.print("Pot : ");
  lcd.print(nilaiPotensio);
  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print("L:");
  lcd.print(nilaiLED);

  lcd.setCursor(8, 1);
  lcd.print("B:");
  lcd.print(nilaiBuzzer);
  lcd.print(" ");

  delay(200);

  Serial.println();
}
