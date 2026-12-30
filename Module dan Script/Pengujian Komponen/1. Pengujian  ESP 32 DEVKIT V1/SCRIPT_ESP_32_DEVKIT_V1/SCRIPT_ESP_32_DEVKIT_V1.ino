#define LED_BUILTIN 2

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.println("=================================");
  Serial.println("ESP32 DevKit V1 Booting...");
  Serial.println("Booting Berhasil");
  Serial.println("Program Berjalan Normal");
  Serial.println("=================================");
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);

  digitalWrite(LED_BUILTIN, LOW);
  delay(500);

  Serial.print("ESP32 Running... Uptime = ");
  Serial.print(millis() / 1000);
  Serial.println(" detik");
}
