#define BUTTON_PIN 4      // Push Button (INPUT_PULLUP, aktif LOW)
#define BUZZER_PIN 23     // Active Buzzer
#define LED_PIN    2      // Lampu / LED (sesuaikan dengan pin di trainer kit)

bool statusOutput = false;
bool buttonLama = HIGH;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Serial.println("=================================");
  Serial.println("PENGUJIAN PUSH BUTTON");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
  Serial.println("Tekan tombol untuk ON/OFF buzzer & lampu");
}

void loop() {
  bool buttonSekarang = digitalRead(BUTTON_PIN);

  // Tombol baru ditekan (transisi HIGH -> LOW)
  if (buttonLama == HIGH && buttonSekarang == LOW) {
    statusOutput = !statusOutput;

    if (statusOutput) {
      digitalWrite(BUZZER_PIN, HIGH);
      digitalWrite(LED_PIN, HIGH);
      Serial.println("Buzzer ON | Lampu ON");
    } else {
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(LED_PIN, LOW);
      Serial.println("Buzzer OFF | Lampu OFF");
    }

    delay(200);   // Debounce
  }

  buttonLama = buttonSekarang;
}
