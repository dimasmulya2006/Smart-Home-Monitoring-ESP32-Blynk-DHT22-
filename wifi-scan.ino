// --- Konfigurasi Blynk ---
#define BLYNK_TEMPLATE_ID "TMPL6p9iWaiMs"
#define BLYNK_TEMPLATE_NAME "smarthome"
#define BLYNK_AUTH_TOKEN "QaLHfR0NNE2I356ASP61s5adn8SCR13x"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// --- Definisi Pin Komponen ---
#define DHTPIN 15      // Pin SDA/Data DHT22
#define DHTTYPE DHT22  // Tipe Sensor DHT22
#define LED_MERAH 25   // LED merah = sistem mati
#define LED_HIJAU 26   // LED hijau = sistem menyala
#define BUZZER 27      // Pin Buzzer

// --- Batas Suhu Dingin ---
#define BATAS_DINGIN 25.0

// --- Kredensial WiFi Wokwi ---
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Fungsi untuk membaca sensor dan mengeksekusi logika
void pantauKondisi() {
  // 1. Baca suhu dari sensor DHT22
  float suhu = dht.readTemperature();

  // Cek apakah sensor berhasil terbaca
  if (isnan(suhu)) {
    Serial.println("Gagal membaca dari sensor DHT22!");
    return;
  }

  // 2. Rumus Simulasi Kelembaban
  float kelembaban_simulasi = 100.0 - (suhu * 1.2);

  // Mencegah nilai kelembaban menjadi minus
  if (kelembaban_simulasi < 0) {
    kelembaban_simulasi = 0;
  }

  // 3. Tampilkan data di Serial Monitor
  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" °C | Kelembaban: ");
  Serial.print(kelembaban_simulasi);
  Serial.println(" %");

  // 4. Kirim data ke Blynk
  Blynk.virtualWrite(V0, suhu);                 // Gauge suhu
  Blynk.virtualWrite(V1, kelembaban_simulasi);  // Gauge kelembaban

  // 5. Logika kondisi dingin
  // Jika suhu dingin, maka sistem menyala
  if (suhu <= BATAS_DINGIN) {
    // Sistem menyala
    digitalWrite(LED_HIJAU, HIGH);
    digitalWrite(LED_MERAH, LOW);

    // Buzzer menyala
    tone(BUZZER, 1000);

    // LED widget di Blynk menyala
    Blynk.virtualWrite(V2, 255);

    // Kirim notifikasi event ke Blynk
    Blynk.logEvent("fire_alert", "Kondisi Dingin Terdeteksi! Sistem Menyala.");

    Serial.println(">> STATUS: DINGIN! LED Hijau Menyala & Buzzer Aktif.");
  } else {
    // Sistem mati
    digitalWrite(LED_HIJAU, LOW);
    digitalWrite(LED_MERAH, HIGH);

    // Buzzer mati
    noTone(BUZZER);

    // LED widget di Blynk mati
    Blynk.virtualWrite(V2, 0);

    Serial.println(">> STATUS: TIDAK DINGIN. LED Merah Menyala & Buzzer Mati.");
  }

  Serial.println("-------------------------");
}

void setup() {
  Serial.begin(115200);

  // Set mode pin output
  pinMode(LED_MERAH, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Keadaan awal: sistem mati
  digitalWrite(LED_MERAH, HIGH);
  digitalWrite(LED_HIJAU, LOW);
  noTone(BUZZER);

  dht.begin();

  Serial.println("Menghubungkan ke WiFi dan Server Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Sensor dibaca setiap 2 detik
  timer.setInterval(2000L, pantauKondisi);
}

void loop() {
  Blynk.run();
  timer.run();
}