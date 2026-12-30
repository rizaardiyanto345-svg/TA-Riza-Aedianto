//=====================================================
// Program Monitoring Suhu dan Kelembapan
// ESP32 + DHT11 + OLED SSD1306 + Bluetooth
//=====================================================

//====================== Library ======================

#include <SPI.h>
#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <BluetoothSerial.h>
#include <DHT.h>

//====================== OLED =========================

#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   32
#define OLED_RESET      -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//====================== DHT11 ========================

#define DHTPIN          4
#define DHTTYPE         DHT11

DHT dht(DHTPIN, DHTTYPE);

//==================== Bluetooth ======================

BluetoothSerial ESP_BT;

//======================= Pin =========================

const int SDA_PIN = 21;
const int SCL_PIN = 22;

//===================== Variabel ======================

float temperatur = 0.0;
float kelembapan = 0.0;

int incoming;

//=====================================================
// Setup
//=====================================================

void setup() {

  Serial.begin(115200);

  dht.begin();

  ESP_BT.begin("ESP-32_NObp_19250004");

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.display();
  display.clearDisplay();

  delay(200);

}

//=====================================================
// Loop
//=====================================================

void loop() {

  // Membaca data sensor DHT11
  temperatur = dht.readTemperature();
  kelembapan = dht.readHumidity();

  // Menampilkan data pada OLED
  tampilkan();

  // Menampilkan data pada Serial Monitor
  Serial.printf("Temperatur = %.2f °C\n", temperatur);
  Serial.printf("Kelembapan = %.2f %%RH\n", kelembapan);

  // Membaca data Bluetooth
  incoming = ESP_BT.read();

  // Jika Android mengirim karakter '1' (ASCII = 49)
  if (incoming == 49) {

    ESP_BT.printf("Temperatur = %.2f\n", temperatur);
    ESP_BT.printf("Kelembapan = %.2f\n", kelembapan);

  }

  // Reset nilai incoming
  incoming = 48;

  delay(2000);

}

//=====================================================
// Fungsi Menampilkan Data pada OLED
//=====================================================

void tampilkan() {

  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.print(temperatur);
  display.print(" C");

  display.setCursor(0, 18);
  display.print(kelembapan);
  display.print(" RH");

  display.display();

}
