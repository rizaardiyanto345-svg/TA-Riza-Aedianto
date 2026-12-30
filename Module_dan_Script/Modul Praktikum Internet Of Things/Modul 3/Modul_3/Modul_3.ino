#include <WiFi.h>
#include <FirebaseESP32.h>

#define WIFI_SSID "Riza"
#define WIFI_PASSWORD "riza123456"

// Masukkan URL database tanpa "https://" dan tanpa "/" di akhir
#define FIREBASE_HOST "tugas-akhir-iot-modul-3-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "ynnH7Dp48iPl7zz3PCWvmyAMAS8acIhFJ3hjWGGl"

const int PIN_PIR    = 27;  // Pin OUT sensor HC-SR501 PIR
const int PIN_LED    = 18;   // Pin LED
const int PIN_BUZZER = 4;   // Pin Buzzer

FirebaseData fbdoPir;
FirebaseData fbdoLed;
FirebaseData fbdoBuzzer;
FirebaseAuth auth;
FirebaseConfig config;

int lastPirState = -1;
unsigned long lastPoll = 0;
const unsigned long pollInterval = 500; // Interval baca/kirim data (ms)

void setup() {
  Serial.begin(115200);

  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_LED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi terhubung");

  config.database_url = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  if (millis() - lastPoll >= pollInterval) {
    lastPoll = millis();

    // 1. Baca sensor HC-SR501 PIR (HIGH -> 1, LOW -> 0)
    int pirRaw = digitalRead(PIN_PIR);
    int pirValue = (pirRaw == HIGH) ? 1 : 0;

    // Kirim ke Firebase jika status berubah atau pertama kali jalan
    if (pirValue != lastPirState) {
      lastPirState = pirValue;
      if (Firebase.setInt(fbdoPir, "/modul3/pir_gerak", pirValue)) {
        Serial.print("Kirim /modul3/pir_gerak = ");
        Serial.println(pirValue);
      } else {
        Serial.print("Gagal kirim pir_gerak: ");
        Serial.println(fbdoPir.errorReason());
      }
    }

    // 2. Baca status LED dan Buzzer dari Firebase
    int ledState = 0;
    int buzzerState = 0;

    if (Firebase.getInt(fbdoLed, "/modul3/led")) {
      if (fbdoLed.dataType() == "int") {
        ledState = fbdoLed.intData();
      } else if (fbdoLed.dataType() == "string") {
        ledState = fbdoLed.stringData().toInt();
      }
    }

    if (Firebase.getInt(fbdoBuzzer, "/modul3/buzzer")) {
      if (fbdoBuzzer.dataType() == "int") {
        buzzerState = fbdoBuzzer.intData();
      } else if (fbdoBuzzer.dataType() == "string") {
        buzzerState = fbdoBuzzer.stringData().toInt();
      }
    }

    digitalWrite(PIN_LED, (ledState == 1) ? HIGH : LOW);
    digitalWrite(PIN_BUZZER, (buzzerState == 1) ? HIGH : LOW);
  }
}
