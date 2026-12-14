#include <WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include "DHT.h"
#include <time.h> // untuk sinkronisasi waktu NTP

// =====================
// KONFIGURASI WIFI
// =====================
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"

// =====================
// KONFIGURASI ADAFRUIT IO
// =====================
#define AIO_SERVER "io.adafruit.com"
#define AIO_SERVERPORT 1883
#define AIO_USERNAME "YOUR_ADAFRUIT_IO_USERNAME"
#define AIO_KEY "YOUR_ADAFRUIT_IO_KEY"

// =====================
// KONFIGURASI SENSOR
// =====================
#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 32 // pin ADC untuk soil moisture sensor

DHT dht(DHTPIN, DHTTYPE);

// =====================
// INISIALISASI WIFI & MQTT
// =====================
WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

// =====================
// FEED ADAFRUIT IO
// =====================
Adafruit_MQTT_Publish tempFeed   = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/Temperature");
Adafruit_MQTT_Publish humFeed    = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/Humidity");
Adafruit_MQTT_Publish soilFeed   = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/Soil Moisture");
Adafruit_MQTT_Publish sensorFeed = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/Sensor");

// =====================
// SETUP
// =====================
void setup() {
  Serial.begin(115200);
  delay(10);

  Serial.println();
  Serial.println(F("Menghubungkan ke WiFi..."));
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  // tunggu hingga terkoneksi ke WiFi
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ WiFi terkoneksi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // inisialisasi DHT
  dht.begin();

  // setup waktu lokal (zona waktu WIB = GMT+7)
  configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  Serial.println("Sinkronisasi waktu NTP...");
  delay(2000);
}

// =====================
// LOOP UTAMA
// =====================
void loop() {
  MQTT_connect(); // pastikan koneksi MQTT aktif

  // === Baca sensor DHT11 ===
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println(F("⚠️ Gagal membaca sensor DHT11!"));
    delay(2000);
    return;
  }

  // === Baca sensor kelembapan tanah ===
  int soilValue = analogRead(SOIL_PIN);
  int soilPercent = map(soilValue, 4095, 0, 0, 100); // konversi ke persen (semakin lembab, nilai ADC menurun)

  // === Ambil waktu lokal ===
  time_t now = time(nullptr);
  struct tm* timeInfo = localtime(&now);
  char timeString[25];
  strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M", timeInfo);

  // === Cetak ke Serial Monitor ===
  Serial.print("[");
  Serial.print(timeString);
  Serial.print(" | Tasikmalaya] ");
  Serial.print("🌡 Temp: ");
  Serial.print(t);
  Serial.print(" °C | 💧 Hum: ");
  Serial.print(h);
  Serial.print(" % | 🌿 Soil: ");
  Serial.print(soilPercent);
  Serial.println(" %");

  // === Gabungkan data untuk feed SENSOR (string lengkap) ===
  String sensorData = "[" + String(timeString) + " | Tasikmalaya] " +
                      "Temp: " + String(t) + " °C | Hum: " + String(h) + " % | Soil: " + String(soilPercent) + " %";

  // === Kirim data ke Adafruit IO ===
  tempFeed.publish(t);
  humFeed.publish(h);
  soilFeed.publish((float)soilPercent);  // ✅ sudah dikonversi ke float
  sensorFeed.publish(sensorData.c_str());

  delay(30000); // kirim setiap 30 detik
}

// =====================
// KONEKSI MQTT
// =====================
void MQTT_connect() {
  int8_t ret;

  // jika sudah terkoneksi, keluar
  if (mqtt.connected()) return;

  Serial.print("🔗 Menghubungkan ke Adafruit IO... ");
  uint8_t retries = 3;

  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Coba lagi dalam 5 detik...");
    mqtt.disconnect();
    delay(5000);
    retries--;

    if (retries == 0) {
      Serial.println("❌ Gagal koneksi ke Adafruit IO. Restart ESP32 diperlukan.");
      while (1); // berhenti
    }
  }

  Serial.println("✅ Terkoneksi ke Adafruit IO!");
}
