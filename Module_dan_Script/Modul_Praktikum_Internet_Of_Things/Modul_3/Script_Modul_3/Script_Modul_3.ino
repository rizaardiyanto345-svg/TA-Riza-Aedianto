#include <WiFi.h>
#include <WebServer.h>

// Ganti dengan SSID dan Password WiFi Anda
const char* ssid     = "Riza";
const char* password = "riza123456";

const int PIR_PIN    = 27;
const int LED_PIN    = 2;
const int BUZZER_PIN = 25;

// Set true jika modul LED/Buzzer/Relay Anda active-low
const bool ACTIVE_LOW = false;

bool ledState    = false;
bool buzzerState = false;

WebServer server(80);

void writeOutput(int pin, bool on) {
  if (ACTIVE_LOW) {
    digitalWrite(pin, on ? LOW : HIGH);
  } else {
    digitalWrite(pin, on ? HIGH : LOW);
  }
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Monitoring PIR - LED & Buzzer</title>
  <style>
    * { box-sizing: border-box; }
    body {
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      background: #0f172a;
      color: #f8fafc;
      margin: 0;
      min-height: 100vh;
      display: flex;
      justify-content: center;
      align-items: center;
      padding: 20px;
    }
    .container {
      width: 100%;
      max-width: 660px;
      background: #1e293b;
      border-radius: 18px;
      padding: 24px;
      box-shadow: 0 14px 34px rgba(0, 0, 0, 0.35);
    }
    h2 {
      margin: 0 0 10px;
      text-align: center;
    }
    .pir-notif {
      text-align: center;
      padding: 11px 14px;
      border-radius: 10px;
      font-weight: 700;
      margin-bottom: 20px;
      background: #1e3a8a;
      color: #bfdbfe;
    }
    .pir-notif.active {
      background: #991b1b;
      color: #fecaca;
    }
    .grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
      gap: 18px;
    }
    .card {
      background: #0f172a;
      border: 1px solid #334155;
      border-radius: 14px;
      padding: 22px 18px;
      text-align: center;
    }
    .card h3 {
      margin: 0 0 12px;
      font-size: 1.05rem;
    }
    .icon-svg {
      width: 82px;
      height: 82px;
      margin: 6px auto 14px;
      display: block;
      transition: fill 0.25s ease, color 0.25s ease, filter 0.25s ease;
    }
    .icon-svg.off {
      fill: #3b82f6;   /* Biru saat mati */
      color: #3b82f6;
      filter: drop-shadow(0 0 10px rgba(59, 130, 246, 0.65));
    }
    .icon-svg.on {
      fill: #ef4444;   /* Merah saat menyala */
      color: #ef4444;
      filter: drop-shadow(0 0 14px rgba(239, 68, 68, 0.85));
    }
    .notif-badge {
      display: inline-block;
      padding: 7px 14px;
      border-radius: 999px;
      font-weight: 700;
      font-size: 0.95rem;
      background: #1d4ed8;
      color: #eff6ff;
    }
    .notif-badge.on {
      background: #dc2626;
      color: #fef2f2;
    }
    .footer-note {
      margin-top: 18px;
      text-align: center;
      font-size: 0.82rem;
      color: #94a3b8;
    }
  </style>
</head>
<body>
  <div class="container">
    <h2>Notifikasi Sensor PIR (HC-SR501)</h2>
    <div id="pirNotif" class="pir-notif">Notifikasi PIR: Tidak ada gerakan</div>

    <div class="grid">
      <!-- Notifikasi LED -->
      <div class="card">
        <h3>Status LED</h3>
        <svg id="ledIcon" class="icon-svg off" viewBox="0 0 64 64" aria-label="Icon LED">
          <path d="M32 6C21.5 6 13 14.5 13 25c0 7.2 4 13.5 9.9 16.7.8.4 1.1 1.2 1.1 2.1V48h16v-4.2c0-.9.4-1.7 1.1-2.1C47 38.5 51 32.2 51 25 51 14.5 42.5 6 32 6z"/>
          <rect x="23" y="50" width="18" height="5" rx="2"/>
          <rect x="26" y="56" width="12" height="4" rx="2"/>
        </svg>
        <div id="ledNotif" class="notif-badge">LED Tidak Menyala</div>
      </div>

      <!-- Notifikasi Buzzer -->
      <div class="card">
        <h3>Status Buzzer</h3>
        <svg id="buzzerIcon" class="icon-svg off" viewBox="0 0 64 64" aria-label="Icon Buzzer">
          <path d="M12 24h10l14-12v40L22 40H12z"/>
          <path d="M43 22a14 14 0 0 1 0 20" fill="none" stroke="currentColor" stroke-width="4" stroke-linecap="round"/>
          <path d="M49 16a23 23 0 0 1 0 32" fill="none" stroke="currentColor" stroke-width="4" stroke-linecap="round"/>
        </svg>
        <div id="buzzerNotif" class="notif-badge">Buzzer Tidak Menyala</div>
      </div>
    </div>

    <div class="footer-note">Monitoring otomatis tiap 500 ms (tanpa tombol kontrol)</div>
  </div>

  <script>
    function renderMonitoring(data) {
      const pirNotif = document.getElementById('pirNotif');
      if (data.pir) {
        pirNotif.textContent = 'Notifikasi PIR: Gerakan terdeteksi';
        pirNotif.classList.add('active');
      } else {
        pirNotif.textContent = 'Notifikasi PIR: Tidak ada gerakan';
        pirNotif.classList.remove('active');
      }

      const ledIcon  = document.getElementById('ledIcon');
      const ledNotif = document.getElementById('ledNotif');
      ledIcon.classList.toggle('on', Boolean(data.led));
      ledIcon.classList.toggle('off', !data.led);
      ledNotif.classList.toggle('on', Boolean(data.led));
      ledNotif.textContent = data.led ? 'LED Menyala' : 'LED Tidak Menyala';

      const buzzerIcon  = document.getElementById('buzzerIcon');
      const buzzerNotif = document.getElementById('buzzerNotif');
      buzzerIcon.classList.toggle('on', Boolean(data.buzzer));
      buzzerIcon.classList.toggle('off', !data.buzzer);
      buzzerNotif.classList.toggle('on', Boolean(data.buzzer));
      buzzerNotif.textContent = data.buzzer ? 'Buzzer Menyala' : 'Buzzer Tidak Menyala';
    }

    async function fetchState() {
      try {
        const res = await fetch('/state');
        if (!res.ok) return;
        const data = await res.json();
        renderMonitoring(data);
      } catch (err) {
        console.error('Gagal mengambil status:', err);
      }
    }

    window.addEventListener('DOMContentLoaded', () => {
      fetchState();
      setInterval(fetchState, 500);
    });
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleState() {
  int pirState = digitalRead(PIR_PIN);
  String json = "{";
  json += "\"pir\":" + String(pirState == HIGH ? "true" : "false") + ",";
  json += "\"led\":" + String(ledState ? "true" : "false") + ",";
  json += "\"buzzer\":" + String(buzzerState ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  writeOutput(LED_PIN, false);
  writeOutput(BUZZER_PIN, false);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Terhubung!");
  Serial.print("Buka browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/state", handleState);
  server.begin();
}

void loop() {
  server.handleClient();

  int pirState = digitalRead(PIR_PIN);
  bool detected = (pirState == HIGH);

  if (detected != ledState || detected != buzzerState) {
    ledState = detected;
    buzzerState = detected;
    writeOutput(LED_PIN, ledState);
    writeOutput(BUZZER_PIN, buzzerState);
    Serial.println(detected ? "PIR HIGH -> LED & Buzzer Menyala" : "PIR LOW -> LED & Buzzer Mati");
  }
}
