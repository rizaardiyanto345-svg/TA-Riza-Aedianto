#define BUTTON_PIN 4      // Push Button
#define BUZZER_PIN 23     // Active Buzzer

bool statusBuzzer = false;
bool buttonLama = HIGH;

void setup() {

  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("=================================");
  Serial.println("PENGUJIAN PUSH BUTTON");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
  Serial.println("Tekan tombol untuk ON/OFF buzzer");
}

void loop() {

  bool buttonSekarang = digitalRead(BUTTON_PIN);

  // Tombol baru ditekan
  if (buttonLama == HIGH && buttonSekarang == LOW) {

    statusBuzzer = !statusBuzzer;

    if (statusBuzzer) {

      digitalWrite(BUZZER_PIN, HIGH);
      Serial.println("Buzzer ON");

    } else {

      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("Buzzer OFF");

    }

    delay(200);   // Debounce
  }

  buttonLama = buttonSekarang;
}
