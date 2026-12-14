#include "WiFi.h"
#include "AdafruitIO_WiFi.h"

#define IO_USERNAME  "YOUR_ADAFRUIT_IO_USERNAME"
#define IO_KEY       "YOUR_ADAFRUIT_IO_KEY"

#define WIFI_SSID    "YOUR_WIFI_SSID"
#define WIFI_PASS    "YOUR_WIFI_PASSWORD"

// Inisialisasi koneksi ke Adafruit IO
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS);

// Inisialisasi feed
AdafruitIO_Feed *exhaust1 = io.feed("DC Fan 1");
AdafruitIO_Feed *exhaust2 = io.feed("DC Fan 2");
AdafruitIO_Feed *exhaust3 = io.feed("DC Fan 3");
AdafruitIO_Feed *pompa   = io.feed("Water Pump");

// Pin relay
int relay1 = 26;  // CH1 - DC Fan 1
int relay2 = 27;  // CH2 - DC Fan 2
int relay3 = 25;  // CH3 - DC Fan 3
int relay4 = 33;  // CH4 - Water Pump

void setup() {
  Serial.begin(115200);

  // Set semua relay sebagai output
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(relay3, OUTPUT);
  pinMode(relay4, OUTPUT);

  // Matikan semua relay di awal
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
  digitalWrite(relay3, HIGH);
  digitalWrite(relay4, HIGH);

  Serial.print("Menghubungkan ke Adafruit IO");
  io.connect();

  // Callback untuk setiap feed
  exhaust1->onMessage(handleExhaust1);
  exhaust2->onMessage(handleExhaust2);
  exhaust3->onMessage(handleExhaust3);
  pompa->onMessage(handlePompa);

  // Tunggu sampai terhubung
  while(io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("\n✅ Terkoneksi ke Adafruit IO!");
}

void loop() {
  io.run(); // menjaga koneksi dengan server tetap aktif
}

// ====== Callback untuk tiap feed ======
void handleExhaust1(AdafruitIO_Data *data) {
  Serial.print("ExaustFan 1: ");
  Serial.println(data->value());
  if (data->toString() == "ON") {
    digitalWrite(relay1, LOW);
    Serial.println("💨 ExaustFan 1 HIDUP");
  } else {
    digitalWrite(relay1, HIGH);
    Serial.println("💨 ExaustFan 1 MATI");
  }
}

void handleExhaust2(AdafruitIO_Data *data) {
  Serial.print("ExaustFan 2: ");
  Serial.println(data->value());
  if (data->toString() == "ON") {
    digitalWrite(relay2, LOW);
    Serial.println("💨 ExaustFan 2 HIDUP");
  } else {
    digitalWrite(relay2, HIGH);
    Serial.println("💨 ExaustFan 2 MATI");
  }
}

void handleExhaust3(AdafruitIO_Data *data) {
  Serial.print("ExaustFan 3: ");
  Serial.println(data->value());
  if (data->toString() == "ON") {
    digitalWrite(relay3, LOW);
    Serial.println("💨 ExaustFan 3 HIDUP");
  } else {
    digitalWrite(relay3, HIGH);
    Serial.println("💨 ExaustFan 3 MATI");
  }
}

void handlePompa(AdafruitIO_Data *data) {
  Serial.print("Pompa: ");
  Serial.println(data->value());
  if (data->toString() == "ON") {
    digitalWrite(relay4, LOW);
    Serial.println("💧 Pompa HIDUP");
  } else {
    digitalWrite(relay4, HIGH);
    Serial.println("💧 Pompa MATI");
  }
}
