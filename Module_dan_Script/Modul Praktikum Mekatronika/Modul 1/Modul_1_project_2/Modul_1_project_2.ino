//=========================================
// Modul 1 - Praktik 2 (Mekatronika)
// Toggle 3 LED & 1 Buzzer Aktif dengan 1 Tombol
// ESP32 DevKit V1 (Tanpa IoT)
//=========================================

const int BUZZER_PIN = 23;
const int BUTTON_PIN = 4;   // Coba 4 jika jalur GPIO 5 bermasalah
const int LED_MERAH  = 2;
const int LED_BIRU   = 18;
const int LED_HIJAU  = 13;

bool statusSistem = false;
int lastBtn = HIGH;

void setAll(bool on) {
  uint8_t v = on ? HIGH : LOW;
  digitalWrite(LED_MERAH, v);
  digitalWrite(LED_BIRU, v);
  digitalWrite(LED_HIJAU, v);
  digitalWrite(BUZZER_PIN, v);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_MERAH, OUTPUT);
  pinMode(LED_BIRU, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setAll(false);
}

void loop() {
  int btn = digitalRead(BUTTON_PIN);

  if (lastBtn == HIGH && btn == LOW) {
    statusSistem = !statusSistem;
    setAll(statusSistem);
    Serial.println(statusSistem ? "ON" : "OFF");
    delay(200);
  }
  lastBtn = btn;
}
