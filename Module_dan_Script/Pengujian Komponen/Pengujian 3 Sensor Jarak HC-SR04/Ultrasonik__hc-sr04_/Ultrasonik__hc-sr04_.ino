#define TRIG_PIN 18
#define ECHO_PIN 19

long durasi;
float jarak;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("=================================");
  Serial.println("PENGUJIAN SENSOR HC-SR04");
  Serial.println("ESP32 DevKit V1");
  Serial.println("=================================");
}

void loop() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  durasi = pulseIn(ECHO_PIN, HIGH, 30000);

  if (durasi == 0) {

    Serial.println("Objek tidak terdeteksi");

  } else {

    jarak = durasi * 0.0343 / 2;

    Serial.print("Jarak Objek : ");
    Serial.print(jarak, 1);
    Serial.println(" cm");
  }

  Serial.println("-------------------------");

  delay(500);
}
