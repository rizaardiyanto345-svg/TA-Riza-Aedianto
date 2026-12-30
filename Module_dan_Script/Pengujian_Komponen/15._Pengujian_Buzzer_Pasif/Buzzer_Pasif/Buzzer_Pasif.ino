#define BUZZER_PIN 23

#define CHANNEL     0
#define RESOLUTION  8

// Frekuensi nada
#define C4  262
#define D4  294
#define E4  330
#define F4  349
#define G4  392
#define A4  440
#define B4  494
#define C5  523

void setup() {

  Serial.begin(115200);

  Serial.println("=================================");
  Serial.println("   PASSIVE BUZZER - ULANG TAHUN");
  Serial.println("   ESP32 DevKit V1");
  Serial.println("=================================");

  ledcSetup(CHANNEL, 1000, RESOLUTION);
  ledcAttachPin(BUZZER_PIN, CHANNEL);
}

void bunyi(int nada, int durasi) {

  ledcWriteTone(CHANNEL, nada);
  delay(durasi);

  // Jeda antar nada
  ledcWriteTone(CHANNEL, 0);
  delay(50);
}

void loop() {

  Serial.println("SELAMAT ULANG TAHUN");
  Serial.println("------------------------");

  // Selamat ulang tahun
  Serial.println("Selamat ulang tahun");

  bunyi(C4, 250);
  bunyi(C4, 250);
  bunyi(D4, 500);
  bunyi(C4, 500);
  bunyi(F4, 500);
  bunyi(E4, 700);

  // Selamat ulang tahun
  Serial.println("Selamat ulang tahun");

  bunyi(C4, 250);
  bunyi(C4, 250);
  bunyi(D4, 500);
  bunyi(C4, 500);
  bunyi(G4, 500);
  bunyi(F4, 700);

  // Selamat ulang tahun
  Serial.println("Selamat ulang tahun");

  bunyi(C4, 250);
  bunyi(C4, 250);
  bunyi(C5, 500);
  bunyi(A4, 500);
  bunyi(F4, 500);
  bunyi(E4, 500);
  bunyi(D4, 700);

  // Semoga panjang umur
  Serial.println("Semoga panjang umur");

  bunyi(A4, 250);
  bunyi(A4, 250);
  bunyi(A4, 500);
  bunyi(F4, 500);
  bunyi(G4, 500);
  bunyi(F4, 700);

  // Matikan buzzer
  ledcWriteTone(CHANNEL, 0);

  Serial.println("Buzzer OFF");
  Serial.println("------------------------");

  delay(3000);
}
