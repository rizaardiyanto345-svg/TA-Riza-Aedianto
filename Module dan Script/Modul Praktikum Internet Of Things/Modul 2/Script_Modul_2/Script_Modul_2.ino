#include <BluetoothSerial.h>
#include <DHT.h>

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to enable it
#endif

// Konfigurasi pin ESP32 (sesuaikan dengan rangkaianmu)
#define DHTPIN 4          // Pin data DHT11
#define DHTTYPE DHT11     // Sensor DHT11
#define LED_PIN 18         // Pin LED (gunakan resistor 220-330 ohm jika LED eksternal)
#define BUZZER_PIN 27     // Pin sinyal (+) buzzer aktif

BluetoothSerial SerialBT;
DHT dht(DHTPIN, DHTTYPE);

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 1500; // Kirim data tiap 1,5 detik

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Sensor_Monitor");

  dht.begin();

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("ESP32 siap. Menunggu koneksi Bluetooth...");
}

void loop() {
  // 1. Terima perintah dari MIT App Inventor ("1", "B", "0", "S")
  while (SerialBT.available() > 0) {
    char cmd = SerialBT.read();

    if (cmd == '1') {
      digitalWrite(LED_PIN, HIGH);     // LED menyala
    } else if (cmd == 'B') {
      digitalWrite(BUZZER_PIN, HIGH);  // Buzzer aktif menyala
    } else if (cmd == '0') {
      digitalWrite(LED_PIN, LOW);      // LED mati
    } else if (cmd == 'S') {
      digitalWrite(BUZZER_PIN, LOW);   // Buzzer aktif mati
    }
  }

  // 2. Kirim data suhu dan kelembaban format: suhu,kelembaban
  unsigned long currentMillis = millis();
  if (currentMillis - lastSendTime >= sendInterval) {
    lastSendTime = currentMillis;

    float kelembaban = dht.readHumidity();
    float suhu = dht.readTemperature();

    if (!isnan(suhu) && !isnan(kelembaban)) {
      // Contoh kirim: 31.5,62 (tanpa spasi agar mudah di-split dengan "," di App Inventor)
      String dataKirim = String(suhu, 1) + "," + String(kelembaban, 0);
      SerialBT.println(dataKirim);
      Serial.println("Terkirim: " + dataKirim);
    } else {
      Serial.println("Gagal membaca data dari DHT11");
    }
  }
}
