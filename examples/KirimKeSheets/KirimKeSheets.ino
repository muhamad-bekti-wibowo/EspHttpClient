// Kirim data ESP32 / ESP8266 ke Google Sheets lewat Apps Script.
// Isi AppsScript.gs ditempel di Google Sheets (Extensions > Apps Script), bukan di sini.
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <EspHttpClient.h>

// Tiga hal yang diganti. URL-nya rahasia, jangan dibagikan.
const char *WIFI_SSID = "NAMA_WIFI";
const char *WIFI_PASS = "SANDI_WIFI";
const char *SCRIPT_URL = "URL_WEB_APP_KAMU";  // berakhiran /exec

EspHttpClient http;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" terhubung");
  http.setTimeout(20000);  // Apps Script kadang butuh beberapa detik
}

void loop() {
  // Angka acak untuk latihan. Nanti ganti dengan pembacaan sensor.
  float suhu = random(250, 350) / 10.0;
  int kelembapan = random(40, 90);

  String data = "{\"suhu\":" + String(suhu, 1) +
                ",\"kelembapan\":" + String(kelembapan) + "}";
  Serial.println("Kirim: " + data);

  String balasan = http.post(SCRIPT_URL, data);

  // Status 200 saja belum cukup: halaman login Google juga bisa berstatus 200.
  if (http.ok() && balasan == "OK") {
    Serial.println("Berhasil masuk ke Sheets");
  } else {
    Serial.println("Gagal, status " + String(http.lastStatusCode()) + " " + http.lastError());
    Serial.println(balasan.substring(0, 200));
  }
  delay(10000);  // tunggu 10 detik
}
