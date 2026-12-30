#define BUZZER_PIN 23      // Pin buzzer

void setup() {

  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("=================================");
  Serial.println("PENGUJIAN BUZZER");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
}

void loop() {

  // Buzzer ON
  digitalWrite(BUZZER_PIN, HIGH);
  Serial.println("Buzzer ON");
  delay(1000);

  // Buzzer OFF
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Buzzer OFF");
  delay(1000);
}
