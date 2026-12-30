#include <DHT.h>

// Konfigurasi sensor DHT11
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {

  Serial.begin(115200);

  dht.begin();

  Serial.println("=================================");
  Serial.println("PENGUJIAN SENSOR DHT11");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
}

void loop() {

  float suhu = dht.readTemperature();
  float kelembaban = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembaban)) {

    Serial.println("Gagal membaca sensor DHT11!");
    Serial.println("Periksa koneksi sensor.");
  }

  else {

    Serial.print("Suhu        : ");
    Serial.print(suhu,1);
    Serial.println(" °C");

    Serial.print("Kelembaban  : ");
    Serial.print(kelembaban,1);
    Serial.println(" %RH");

    Serial.println("-------------------------------");
  }

  delay(2000);
}
