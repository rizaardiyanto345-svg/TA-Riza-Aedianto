#define LDR_PIN 34

// Batas ADC
#define BATAS_TERANG 1000
#define BATAS_GELAP 3000

void setup() {
  Serial.begin(115200);

  // ADC ESP32 12-bit
  // Nilai ADC: 0 - 4095
  analogReadResolution(12);

  Serial.println("======================================");
  Serial.println("       PENGUJIAN SENSOR LDR");
  Serial.println("======================================");
  Serial.println("Senter = TERANG");
  Serial.println("LDR ditutup = GELAP");
  Serial.println();
}

void loop() {

  // Membaca nilai ADC
  int nilaiADC = analogRead(LDR_PIN);

  Serial.print("Nilai ADC : ");
  Serial.print(nilaiADC);
  Serial.print(" | Kondisi : ");

  // Karena karakteristik LDR terbalik:
  // ADC kecil  = cahaya terang
  // ADC besar  = cahaya gelap

  if (nilaiADC <= BATAS_TERANG) {
    Serial.println("TERANG");
  }
  else if (nilaiADC < BATAS_GELAP) {
    Serial.println("REDUP");
  }
  else {
    Serial.println("GELAP");
  }

  delay(1000);
}
