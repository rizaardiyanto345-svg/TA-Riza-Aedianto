#define LED_PIN 18      // Pin LED

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  Serial.println("=================================");
  Serial.println("PENGUJIAN LED");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
}

void loop() {

  // LED menyala
  digitalWrite(LED_PIN, HIGH);
  Serial.println("LED ON");
  delay(1000);      // Delay 1 detik

  // LED mati
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED OFF");
  delay(1000);      // Delay 1 detik
}
