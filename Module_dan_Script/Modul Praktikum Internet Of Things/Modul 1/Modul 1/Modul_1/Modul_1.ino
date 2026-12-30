#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// 1. Konfigurasi Wi-Fi & Firebase
#define WIFI_SSID "Riza"
#define WIFI_PASSWORD "riza123456"
#define API_KEY "AIzaSyBw-tDt8ZReVzi7TAiSd-GfTbgdKJWubtg"
#define DATABASE_URL "https://project-1f92e-default-rtdb.firebaseio.com"

// 2. Pin GPIO pada ESP32 DevKit V1 (sesuaikan dengan pin header trainer kit Anda)
#define TRIG_PIN 5
#define ECHO_PIN 18
#define LED_PIN 2

// Batas jarak aktif LED dalam milimeter (mm)
const float BATAS_JARAK_MM = 30.0f;

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long sendDataPrevMillis = 0;
bool signupOK = false;

float bacaJarakMm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long durasi = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30 ms
  if (durasi == 0) {
    return -1.0f; // tidak ada pantulan / di luar jangkauan
  }
  // 0.0343 cm/us = 0.343 mm/us; dibagi 2 untuk jarak pergi-pulang
  return (durasi * 0.343f) / 2.0f;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // pastikan LED mati di awal

  // Koneksi ke jaringan Wi-Fi (2.4 GHz)
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menghubungkan ke Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.print("Terhubung ke Wi-Fi! IP: ");
  Serial.println(WiFi.localIP());

  // Konfigurasi Firebase sebelum begin() dan signUp()
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  config.token_status_callback = tokenStatusCallback;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // Autentikasi Anonymous (pastikan Anonymous sign-in aktif di Firebase Console)
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("Terhubung ke Firebase (Auth Anonymous sukses)");
    signupOK = true;
  } else {
    Serial.printf("Gagal autentikasi Firebase: %s\n", config.signer.signupError.message.c_str());
  }
}

void loop() {
  if (Firebase.ready() && signupOK && (millis() - sendDataPrevMillis > 2000 || sendDataPrevMillis == 0)) {
    sendDataPrevMillis = millis();

    // A. Baca jarak sensor (dalam mm) dan tentukan status LED
    float jarakMm = bacaJarakMm();
    bool nyalakanLed = false;

    if (jarakMm >= 0) {
      Serial.print("Jarak Sensor: ");
      Serial.print(jarakMm, 1);
      Serial.println(" mm");

      // LED menyala jika jarak <= 30 mm
      nyalakanLed = (jarakMm <= BATAS_JARAK_MM);

      // Kirim nilai jarak ke Firebase
      if (Firebase.RTDB.setFloat(&fbdo, "/modul1/jarak_mm", jarakMm)) {
        Serial.println("Data jarak terkirim ke Firebase (/modul1/jarak_mm)");
      } else {
        Serial.println("Gagal kirim jarak: " + fbdo.errorReason());
      }
    } else {
      Serial.println("Objek di luar jangkauan sensor -> LED OFF");
      nyalakanLed = false;
    }

    // B. Terapkan logika ke pin LED secara langsung
    digitalWrite(LED_PIN, nyalakanLed ? HIGH : LOW);
    Serial.println(nyalakanLed ? "Status LED: HIDUP (<= 30 mm)" : "Status LED: MATI");

    // C. Sinkronkan status LED ke Firebase (/modul1/led_status)
    String statusTeks = nyalakanLed ? "ON" : "OFF";
    if (Firebase.RTDB.setString(&fbdo, "/modul1/led_status", statusTeks)) {
      Serial.println("Status LED terkirim ke Firebase (/modul1/led_status): " + statusTeks);
    } else {
      Serial.println("Gagal kirim status LED: " + fbdo.errorReason());
    }
  }
}
