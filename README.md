# EspHttpClient

HTTP/HTTPS client ringan untuk **ESP8266** dan **ESP32**. Satu file header, tanpa dependensi tambahan.
Redirect diikuti otomatis, jadi mudah dipakai untuk **mengirim data sensor ke Google Sheets** lewat Apps Script.

## Fitur
- Metode `GET`, `POST`, `PUT`, `DELETE`, `PATCH`.
- Redirect otomatis (301/302/303/307/308) dengan batas maksimum.
- Header kustom, Bearer token, dan Content-Type yang bisa diganti.
- Timeout yang bisa diatur.
- Membaca kode status HTTP dan pesan kesalahan.
- HTTPS lewat `WiFiClientSecure` (lihat catatan keamanan di bawah).

## Instalasi
- **Arduino IDE:** unduh ZIP dari halaman Releases, lalu *Sketch > Include Library > Add .ZIP Library*.
- **PlatformIO:** tambahkan di `platformio.ini`:
  ```ini
  lib_deps = https://github.com/muhamad-bekti-wibowo/EspHttpClient
  ```

## Contoh singkat
```cpp
#include <EspHttpClient.h>
EspHttpClient http;

String res = http.post("https://script.google.com/macros/s/XXXX/exec", "{\"suhu\":28.5}");
if (http.ok()) Serial.println("Terkirim: " + res);
else Serial.println("Gagal: " + String(http.lastStatusCode()) + " " + http.lastError());
```
Contoh lengkap ada di folder [`examples/`](examples): `BasicGet` dan `GoogleSheets` (lengkap dengan Apps Script-nya).

## Fungsi
| Fungsi | Keterangan |
|---|---|
| `get(url)`, `del(url)` | Mengembalikan isi respons |
| `post/put/patch(url, payload)` | Mengirim payload, mengembalikan isi respons |
| `sendRequest(url, metode, payload)` | Metode bebas |
| `addHeader(nama, nilai)` | Maksimal `MAX_HEADERS` (10). Nama sama = diganti. Mengembalikan `false` kalau penuh |
| `clearHeaders()` | Hapus semua header kustom |
| `setContentType(tipe)` | Ganti `application/json` bawaan |
| `setToken(token)` | Menambah `Authorization: Bearer ...` |
| `setTimeout(ms)` | Bawaan 10000 |
| `setMaxRedirects(n)` | Bawaan 5 |
| `setPreserveMethod(true)` | Pertahankan POST saat redirect (bawaan: ikut standar, jadi GET) |
| `lastStatusCode()` | Kode status terakhir. 0 atau negatif berarti gagal terhubung |
| `lastError()` | Pesan kesalahan terakhir |
| `ok()` | `true` kalau status 2xx |
| `debug(true)` | Cetak log ke Serial |

## Catatan penting
- **Sertifikat HTTPS tidak diverifikasi** (`setInsecure()`). Data terenkripsi, tetapi identitas server tidak dicek. Jangan dipakai untuk data yang sangat sensitif.
- **Memori ESP8266 terbatas.** Respons dibaca sebagai `String`, jadi hindari respons besar.
- URL Apps Script bersifat rahasia: siapa pun yang memilikinya bisa mengirim data ke spreadsheet-mu.

## Perubahan v1.1.0
- Perbaikan: `addHeader` tidak lagi menulis di luar batas memori setelah 10 kali dipanggil.
- Perbaikan: header `Location` kini terbaca, redirect relatif didukung, dan halaman 200 biasa tidak lagi salah dianggap redirect.
- Baru: `lastStatusCode()`, `lastError()`, `ok()`, `clearHeaders()`, `setContentType()`.
- Baru: contoh Google Sheets dan `library.properties`.

## Lisensi
MIT
