// Contoh paling sederhana: GET dan POST dengan EspHttpClient.
// Ganti WIFI_SSID dan WIFI_PASS. Jangan upload password ke GitHub.
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <EspHttpClient.h>

const char *WIFI_SSID = "NAMA_WIFI";
const char *WIFI_PASS = "PASSWORD_WIFI";

EspHttpClient http;

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung, IP: " + WiFi.localIP().toString());

  http.setTimeout(15000);

  String res = http.get("https://httpbin.org/get");
  Serial.println("Status: " + String(http.lastStatusCode()));
  Serial.println(res);

  res = http.post("https://httpbin.org/post", "{\"suhu\":28.5}");
  Serial.println(http.ok() ? "POST berhasil" : "POST gagal: " + http.lastError());
}

void loop() {}
