#define RELAY_PIN 23

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);

  // Kondisi awal relay OFF
  digitalWrite(RELAY_PIN, LOW);

  Serial.println("================================");
  Serial.println("   TEST RELAY OPTOCOUPLER");
  Serial.println("   ESP32");
  Serial.println("================================");
  Serial.println("Relay siap diuji...");
}

void loop() {

  // =========================
  // RELAY ON
  // =========================
  digitalWrite(RELAY_PIN, HIGH);

  Serial.println("RELAY : ON");
  Serial.println("Status : Relay aktif");

  delay(2000);

  // =========================
  // RELAY OFF
  // =========================
  digitalWrite(RELAY_PIN, LOW);

  Serial.println("RELAY : OFF");
  Serial.println("Status : Relay mati");

  delay(2000);
}
