// UJI KIRIM KE GOOGLE SHEETS tanpa sensor: mengirim angka acak dan teks acak.
// Tiap 10 detik satu baris baru muncul di Spreadsheet. Cocok untuk memastikan
// WiFi, URL deploy, dan redirect Apps Script sudah benar sebelum dipasang sensor asli.
//
// Langkah:
//  1. Buat Google Spreadsheet, lalu Extensions > Apps Script.
//  2. Tempel isi AppsScript.gs (folder ini), simpan.
//  3. Deploy > New deployment > Web app. Execute as: Me. Who has access: Anyone.
//  4. Salin URL Web app (berakhiran /exec) ke SCRIPT_URL, isi WiFi, upload.
//  5. Buka Serial Monitor 115200. Status 200 dan "OK" berarti berhasil.
// PERINGATAN: URL itu rahasia. Jangan upload ke GitHub atau tampil di video.
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <EspHttpClient.h>

const char *WIFI_SSID = "NAMA_WIFI";
const char *WIFI_PASS = "PASSWORD_WIFI";
const String SCRIPT_URL = "https://script.google.com/macros/s/ISI_ID_DEPLOY_KAMU/exec";

const unsigned long INTERVAL_MS = 10000;

EspHttpClient http;
unsigned long counter = 0;

String randomText(int len) {
  const char chars[] = "abcdefghijklmnopqrstuvwxyz0123456789";
  String s;
  for (int i = 0; i < len; i++) s += chars[random(0, sizeof(chars) - 1)];
  return s;
}

void setup() {
  Serial.begin(115200);
  delay(200);
  randomSeed(micros());

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung, IP: " + WiFi.localIP().toString());

  http.setTimeout(20000);   // Apps Script kadang butuh beberapa detik
  http.setMaxRedirects(3);  // balasan Apps Script berupa redirect
  // http.debug(true);      // aktifkan untuk melihat detail permintaan
}

void loop() {
  counter++;
  int angka = random(0, 100);
  String teks = randomText(6);

  String body = "{\"id\":" + String(counter) +
                ",\"angka\":" + String(angka) +
                ",\"teks\":\"" + teks + "\"}";

  Serial.println("\nKirim: " + body);
  unsigned long t0 = millis();
  String res = http.post(SCRIPT_URL, body);
  unsigned long dt = millis() - t0;

  if (http.ok()) {
    Serial.println("Status " + String(http.lastStatusCode()) + ", balasan: " + res + " (" + String(dt) + " ms)");
  } else {
    Serial.println("GAGAL. Status " + String(http.lastStatusCode()) + " " + http.lastError());
  }
  delay(INTERVAL_MS);
}
