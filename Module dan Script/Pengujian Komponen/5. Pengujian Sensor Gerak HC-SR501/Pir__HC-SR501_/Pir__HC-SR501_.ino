#define PIR_PIN 27

int statusPIR = LOW;
int statusSebelumnya = LOW;

void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);

  Serial.println("=================================");
  Serial.println("PENGUJIAN SENSOR PIR HC-SR501");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
  Serial.println("Menunggu sensor stabil...");

  delay(30000);

  Serial.println("Sensor siap digunakan.");
}

void loop() {

  statusPIR = digitalRead(PIR_PIN);

  if (statusPIR != statusSebelumnya) {

    if (statusPIR == HIGH) {

      Serial.println("Gerakan Terdeteksi!");

    } else {

      Serial.println("Tidak Ada Gerakan");

    }

    statusSebelumnya = statusPIR;
  }

  delay(100);
}
