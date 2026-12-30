//=====================================================
// Program Sensor Ultrasonik HC-SR04
// Menampilkan Jarak pada OLED SSD1306
// LED & Buzzer Aktif Jika Jarak < 30 mm (3.0 cm)
// ESP32 DevKit V1 (Non-Blocking + Rate-Limited Serial)
//=====================================================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

//====================== OLED =========================
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   32
#define OLED_RESET      -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//======================= Pin =========================
const int BUZZER_PIN = 32;
const int LED_PIN    = 2;
const int TRIG_PIN   = 13;
const int ECHO_PIN   = 12;

const int SDA_PIN    = 21;
const int SCL_PIN    = 22;

//===================== Variabel ======================
const float kec_suara      = 0.034; // cm per mikrodetik
const float BATAS_JARAK_CM = 3.0;   // 30 mm

float jarak              = 0.0;
float jarakTerakhirKirim = -999.0;

// Pengaturan jeda (ms)
const unsigned long INTERVAL_SENSOR  = 100;   // baca sensor tiap 100 ms
const unsigned long INTERVAL_OLED    = 150;   // refresh OLED tiap 150 ms
const unsigned long INTERVAL_SERIAL  = 1000;  // kirim Serial maksimal tiap 1 detik
const float MIN_PERUBAHAN_CM         = 1.0;   // kirim lebih cepat jika berubah >= 1 cm

unsigned long lastSensorMs = 0;
unsigned long lastOledMs   = 0;
unsigned long lastSerialMs = 0;
unsigned long lastBlinkMs  = 0;
bool statusAktif = false;

//=====================================================
// Setup
//=====================================================
void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal terdeteksi");
  }
  display.clearDisplay();
  display.display();
}

//=====================================================
// Loop
//=====================================================
void loop() {
  unsigned long sekarang = millis();

  // 1. Baca sensor secara berkala
  if (sekarang - lastSensorMs >= INTERVAL_SENSOR) {
    lastSensorMs = sekarang;
    bacaJarak();
  }

  // 2. Update OLED tanpa kedip berlebihan
  if (sekarang - lastOledMs >= INTERVAL_OLED) {
    lastOledMs = sekarang;
    tampilkan();
  }

  // 3. Kontrol LED & Buzzer (aktif jika 0 < jarak < 3.0 cm / 30 mm)
  bool bahayaDekat = (jarak > 0.0 && jarak < BATAS_JARAK_CM);

  if (bahayaDekat) {
    int jedaKedip = map((int)(jarak * 10), (int)(BATAS_JARAK_CM * 10), 5, 200, 30);
    jedaKedip = constrain(jedaKedip, 30, 200);

    if (sekarang - lastBlinkMs >= (unsigned long)jedaKedip) {
      lastBlinkMs = sekarang;
      statusAktif = !statusAktif;
      digitalWrite(LED_PIN, statusAktif ? HIGH : LOW);
      digitalWrite(BUZZER_PIN, statusAktif ? HIGH : LOW);
    }
  } else {
    statusAktif = false;
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  // 4. Kirim Serial hanya tiap 1 detik ATAU jika perubahan jarak signifikan
  bool berubahSignifikan = fabs(jarak - jarakTerakhirKirim) >= MIN_PERUBAHAN_CM;
  if ((sekarang - lastSerialMs >= INTERVAL_SERIAL) ||
      (berubahSignifikan && (sekarang - lastSerialMs >= 300))) {
    lastSerialMs = sekarang;
    jarakTerakhirKirim = jarak;
    Serial.printf("Jarak = %.2f cm\n", jarak);
  }
}

//=====================================================
// Fungsi Menampilkan Data pada OLED
//=====================================================
void tampilkan() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 8);
  display.print(jarak, 1);
  display.print(" cm");
  display.display();
}

//=====================================================
// Fungsi Membaca Sensor HC-SR04
//=====================================================
void bacaJarak() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout 30 ms (~5 meter) agar tidak nge-hang jika tidak ada pantulan
  unsigned long durasi = pulseIn(ECHO_PIN, HIGH, 30000);
  if (durasi == 0) {
    jarak = 0.0;
    return;
  }
  jarak = (durasi * kec_suara) / 2.0;
}
