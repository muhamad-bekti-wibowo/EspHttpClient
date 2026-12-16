// Kirim data sensor ke Google Spreadsheet lewat Google Apps Script.
// Langkah: buat Spreadsheet -> Extensions > Apps Script -> tempel isi AppsScript.gs
//          -> Deploy > New deployment > Web app (Execute as: Me, Access: Anyone)
//          -> salin URL Web app ke SCRIPT_URL di bawah.
// PERINGATAN: siapa pun yang punya URL itu bisa mengisi spreadsheet-mu. Jangan dipublikasikan.
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <EspHttpClient.h>

const char *WIFI_SSID = "NAMA_WIFI";
const char *WIFI_PASS = "PASSWORD_WIFI";
const String SCRIPT_URL = "https://script.google.com/macros/s/ISI_ID_DEPLOY_KAMU/exec";

EspHttpClient http;

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println("WiFi terhubung");

  http.setTimeout(20000);  // Apps Script kadang lambat
  http.setMaxRedirects(3); // Apps Script membalas dengan redirect, diikuti otomatis
}

void loop() {
  float suhu = 28.5 + random(-10, 10) / 10.0; // ganti dengan pembacaan sensor aslimu
  String body = "{\"suhu\":" + String(suhu, 1) + "}";

  String res = http.post(SCRIPT_URL, body);
  if (http.ok()) {
    Serial.println("Terkirim: " + res);
  } else {
    Serial.println("Gagal, status " + String(http.lastStatusCode()) + " " + http.lastError());
  }
  delay(10000); // kirim tiap 10 detik
}
