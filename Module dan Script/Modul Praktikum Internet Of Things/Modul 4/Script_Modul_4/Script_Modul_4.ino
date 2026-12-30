#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// 1. Konfigurasi Wi-Fi
const char* WIFI_SSID = "Riza";
const char* WIFI_PASS = "riza123456";

// 2. Konfigurasi EMQX Cloud
const char* MQTT_HOST = "h11d5a7f.aka.ap-southeast-1.emqxsl.com";
const int   MQTT_PORT = 8883;
const char* MQTT_USER = "esp32_riza";
const char* MQTT_PASS = "mqttx_test";
const char* MQTT_CLIENT_ID = "esp32_trainerkit_modul4_riza01";

// 3. Topik Project 4
const char* TOPIC_LDR = "trainerkit/modul4/ldr";
const char* TOPIC_CMD = "trainerkit/modul4/cmd";

// 4. Pin Hardware & Ambang Batas ADC (0-4095)
const int LDR_PIN = 34;
const int LED_PIN = 2;              // Ganti sesuai pin header LED di trainer kit
const int BUZZER_PIN = 27;          // Ganti sesuai pin header Buzzer di trainer kit
const int BATAS_GELAP_MAX = 2500; // <= 2500 gelap, > 2500 terang

// 5. Isi dengan isi file CA Certificate dari EMQX Cloud (opsional jika pakai setInsecure)
const char* EMQX_CA_CERT = R"EOF(
-----BEGIN CERTIFICATE-----
TEMPEL_ISI_SERTIFIKAT_CA_DI_SINI
-----END CERTIFICATE-----
)EOF";

WiFiClientSecure espClient;
PubSubClient mqttClient(espClient);
unsigned long lastPublish = 0;

bool manualLedOverride = false;
bool manualBuzzerOverride = false;
bool manualLedState = false;
bool manualBuzzerState = false;

void setLedState(bool nyala) {
  digitalWrite(LED_PIN, nyala ? HIGH : LOW);
}

void setBuzzerState(bool nyala) {
  digitalWrite(BUZZER_PIN, nyala ? HIGH : LOW);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();
  Serial.printf("Pesan masuk [%s]: %s\n", topic, msg.c_str());

  // Kontrol manual dari MQTTX / MIT App Inventor di topik trainerkit/modul4/cmd
  if (String(topic) == TOPIC_CMD) {
    if (msg.equalsIgnoreCase("LED_ON") || msg.equalsIgnoreCase("ON")) {
      manualLedOverride = true;
      manualLedState = true;
      setLedState(true);
    } else if (msg.equalsIgnoreCase("LED_OFF") || msg.equalsIgnoreCase("OFF")) {
      manualLedOverride = true;
      manualLedState = false;
      setLedState(false);
    } else if (msg.equalsIgnoreCase("BUZZER_ON")) {
      manualBuzzerOverride = true;
      manualBuzzerState = true;
      setBuzzerState(true);
    } else if (msg.equalsIgnoreCase("BUZZER_OFF")) {
      manualBuzzerOverride = true;
      manualBuzzerState = false;
      setBuzzerState(false);
    } else if (msg.equalsIgnoreCase("AUTO")) {
      manualLedOverride = false;
      manualBuzzerOverride = false;
    }
  }
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\nWiFi connected! IP: %s\n", WiFi.localIP().toString().c_str());
}

void connectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("Menghubungkan ke EMQX Cloud...");
    if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASS)) {
      Serial.println("MQTT Connected!");
      mqttClient.subscribe(TOPIC_CMD);
    } else {
      Serial.printf("gagal (rc=%d), coba lagi 3 detik...\n", mqttClient.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setLedState(false);
  setBuzzerState(false);

  connectWiFi();

  // Mode uji aktif sesuai konfigurasi Anda sebelumnya
  espClient.setInsecure();

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(callback);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!mqttClient.connected()) {
    connectMQTT();
  }
  mqttClient.loop();

  if (millis() - lastPublish >= 3000) {
    lastPublish = millis();
    int adcRaw = analogRead(LDR_PIN);

    // Balik skala ADC (0-4095) agar cahaya tinggi -> nilai ADC tinggi
    int adcValue = 4095 - adcRaw;

    bool isGelap = (adcValue <= BATAS_GELAP_MAX);
    String status = isGelap ? "gelap" : "terang";

    // Otomatis: gelap -> LED ON & Buzzer OFF; terang -> LED OFF & Buzzer ON
    bool ledNyala = isGelap;
    bool buzzerNyala = !isGelap;

    if (manualLedOverride) {
      ledNyala = manualLedState;
    }
    if (manualBuzzerOverride) {
      buzzerNyala = manualBuzzerState;
    }

    setLedState(ledNyala);
    setBuzzerState(buzzerNyala);

    String ledStateStr = ledNyala ? "ON" : "OFF";
    String buzzerStateStr = buzzerNyala ? "ON" : "OFF";

    String payload = "{\"adc\":" + String(adcValue) +
                     ",\"adc_raw\":" + String(adcRaw) +
                     ",\"status\":\"" + status +
                     "\",\"led\":\"" + ledStateStr +
                     "\",\"buzzer\":\"" + buzzerStateStr + "\"}";

    mqttClient.publish(TOPIC_LDR, payload.c_str());
    Serial.println("Publish -> " + payload);
  }
}
