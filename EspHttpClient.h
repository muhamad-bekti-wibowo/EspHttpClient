/*
 * EspHttpClient - HTTP/HTTPS client ringan untuk ESP8266 dan ESP32.
 * GET, POST, PUT, DELETE, PATCH, redirect otomatis (cocok untuk Google Apps Script),
 * header kustom, Bearer token, timeout, dan membaca kode status HTTP.
 *
 * Dibuat oleh Muhamad Bekti Wibowo (dengan bantuan Claude), Maret 2025. Direvisi Desember 2026.
 * Lisensi: MIT
 */

#ifndef ESP_HTTP_CLIENT_H
#define ESP_HTTP_CLIENT_H

#include <Arduino.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#elif defined(ESP32)
#include <WiFi.h>
#include <HTTPClient.h>
#else
#error "EspHttpClient hanya mendukung ESP8266 dan ESP32"
#endif
#include <WiFiClientSecure.h>

#define MAX_REDIRECTS 5
#define DEFAULT_TIMEOUT 10000 // 10 detik
#define MAX_HEADERS 10

class EspHttpClient
{
private:
    String _token;
    int _timeout;
    int _maxRedirects;
    bool _preserveMethod; // true: POST tetap POST saat redirect. false: ikut standar (POST -> GET)
    bool _debugEnabled;
    int _lastStatus;
    String _lastError;

    struct Header
    {
        String name;
        String value;
    };
    Header _customHeaders[MAX_HEADERS];
    int _headerCount;

    // Ambil URL dari isi HTML redirect (cadangan kalau tidak ada header Location)
    String extractUrlFromHtml(const String &html)
    {
        int hrefPos = html.indexOf("HREF=\"");
        if (hrefPos == -1)
            hrefPos = html.indexOf("href=\"");
        if (hrefPos == -1)
            return "";
        int startPos = hrefPos + 6;
        int endPos = html.indexOf("\"", startPos);
        if (endPos == -1)
            return "";
        String url = html.substring(startPos, endPos);
        url.replace("&amp;", "&");
        return url;
    }

    // Ubah "/path" menjadi "https://host/path" memakai host dari URL sebelumnya
    String resolveUrl(const String &base, const String &location)
    {
        if (location.startsWith("http://") || location.startsWith("https://"))
            return location;
        int schemeEnd = base.indexOf("://");
        if (schemeEnd == -1)
            return location;
        int hostEnd = base.indexOf('/', schemeEnd + 3);
        String origin = (hostEnd == -1) ? base : base.substring(0, hostEnd);
        if (location.startsWith("/"))
            return origin + location;
        return origin + "/" + location;
    }

    void applyHeaders(HTTPClient &http)
    {
        bool hasContentType = false;
        for (int i = 0; i < _headerCount; i++)
        {
            if (_customHeaders[i].name.equalsIgnoreCase("Content-Type"))
                hasContentType = true;
        }
        if (!hasContentType)
            http.addHeader("Content-Type", "application/json");
        if (_token.length() > 0)
            http.addHeader("Authorization", "Bearer " + _token);
        for (int i = 0; i < _headerCount; i++)
            http.addHeader(_customHeaders[i].name, _customHeaders[i].value);
    }

    // Kirim satu permintaan, ikuti redirect bila ada
    String handleRequest(HTTPClient &http, WiFiClient &client, const String &url, const String &method,
                         const String &payload, int redirectCount)
    {
        const char *wantedHeaders[] = {"Location"};
        http.collectHeaders(wantedHeaders, 1);

        int httpCode;
        if (method.equals("GET"))
            httpCode = http.GET();
        else if (method.equals("POST"))
            httpCode = http.POST(payload);
        else if (method.equals("PUT"))
            httpCode = http.PUT(payload);
        else
            httpCode = http.sendRequest(method.c_str(), payload); // DELETE, PATCH, dll

        _lastStatus = httpCode;
        String responsePayload = "";

        if (httpCode <= 0)
        {
            _lastError = http.errorToString(httpCode);
            if (_debugEnabled)
            {
                Serial.print("Permintaan HTTP gagal: ");
                Serial.println(_lastError);
            }
            return responsePayload;
        }

        responsePayload = http.getString();

        if (httpCode >= 300 && httpCode < 400)
        {
            if (redirectCount >= _maxRedirects)
            {
                _lastError = "Terlalu banyak redirect";
                if (_debugEnabled)
                    Serial.println("Terlalu banyak redirect, mencapai batas maksimum");
                return responsePayload;
            }

            String newUrl = http.header("Location");
            if (newUrl.length() == 0)
                newUrl = extractUrlFromHtml(responsePayload);

            if (newUrl.length() > 0)
            {
                newUrl = resolveUrl(url, newUrl);
                http.end();
                client.stop();

                // 301/302/303: ubah ke GET. 307/308: pertahankan metode.
                bool keep = _preserveMethod || httpCode == 307 || httpCode == 308;
                String redirectMethod = keep ? method : String("GET");

                if (_debugEnabled)
                {
                    Serial.print("Redirect ");
                    Serial.print(httpCode);
                    Serial.print(" ke: ");
                    Serial.println(newUrl);
                }
                return sendRequest(newUrl, redirectMethod, keep ? payload : String(""), redirectCount + 1);
            }
            _lastError = "Redirect tanpa alamat tujuan";
        }

        if (redirectCount == 0 && _debugEnabled)
        {
            Serial.println("Respons diterima:");
            Serial.println(responsePayload.substring(0, 500));
            if (responsePayload.length() > 500)
                Serial.println("... (respons terpotong)");
        }
        return responsePayload;
    }

public:
    EspHttpClient(String token = "", int timeout = DEFAULT_TIMEOUT, int maxRedirects = MAX_REDIRECTS)
    {
        _token = token;
        _timeout = timeout;
        _maxRedirects = maxRedirects;
        _preserveMethod = false;
        _headerCount = 0;
        _debugEnabled = false;
        _lastStatus = 0;
    }

    void setToken(String token) { _token = token; }
    void setTimeout(int timeout) { _timeout = timeout; }
    void setMaxRedirects(int maxRedirects) { _maxRedirects = maxRedirects; }
    void setPreserveMethod(bool preserve) { _preserveMethod = preserve; }
    void debug(bool enable) { _debugEnabled = enable; }

    // Tambah header. Nama yang sama diganti nilainya. Mengembalikan false kalau sudah penuh (MAX_HEADERS).
    bool addHeader(const String &name, const String &value)
    {
        for (int i = 0; i < _headerCount; i++)
        {
            if (_customHeaders[i].name.equalsIgnoreCase(name))
            {
                _customHeaders[i].value = value;
                return true;
            }
        }
        if (_headerCount >= MAX_HEADERS)
            return false;
        _customHeaders[_headerCount].name = name;
        _customHeaders[_headerCount].value = value;
        _headerCount++;
        return true;
    }

    void clearHeaders() { _headerCount = 0; }

    // Ganti Content-Type bawaan (application/json)
    void setContentType(const String &type) { addHeader("Content-Type", type); }

    // Kode status HTTP permintaan terakhir (200, 404, ...). Nilai negatif atau 0 berarti gagal terhubung.
    int lastStatusCode() { return _lastStatus; }

    // Pesan kesalahan permintaan terakhir. Kosong kalau tidak ada.
    String lastError() { return _lastError; }

    // true kalau permintaan terakhir berstatus 2xx
    bool ok() { return _lastStatus >= 200 && _lastStatus < 300; }

    // Kirim permintaan dengan metode apa pun. Parameter redirectCount dipakai internal.
    String sendRequest(const String &url, const String &method = "GET", const String &payload = "", int redirectCount = 0)
    {
        if (redirectCount == 0)
        {
            _lastStatus = 0;
            _lastError = "";
            if (_debugEnabled)
            {
                Serial.print("Free heap sebelum permintaan: ");
                Serial.println(ESP.getFreeHeap());
                Serial.print(method);
                Serial.print(" ");
                Serial.println(url);
                if (payload.length() > 0)
                {
                    Serial.print("Payload: ");
                    Serial.println(payload);
                }
            }
        }

        if (WiFi.status() != WL_CONNECTED)
        {
            _lastError = "WiFi tidak terhubung";
            if (_debugEnabled)
                Serial.println("WiFi tidak terhubung, permintaan dibatalkan.");
            return "";
        }

        HTTPClient http;
        String responsePayload;

        if (url.startsWith("https://"))
        {
            WiFiClientSecure secureClient;
            secureClient.setInsecure(); // sertifikat server TIDAK diverifikasi
            http.begin(secureClient, url);
            http.setTimeout(_timeout);
            applyHeaders(http);
            responsePayload = handleRequest(http, secureClient, url, method, payload, redirectCount);
            http.end();
            secureClient.stop();
        }
        else
        {
            WiFiClient client;
            http.begin(client, url);
            http.setTimeout(_timeout);
            applyHeaders(http);
            responsePayload = handleRequest(http, client, url, method, payload, redirectCount);
            http.end();
            client.stop();
        }

        if (redirectCount == 0 && _debugEnabled)
        {
            Serial.print("HTTP Status Code: ");
            Serial.println(_lastStatus);
            Serial.print("Free heap setelah permintaan: ");
            Serial.println(ESP.getFreeHeap());
        }
        return responsePayload;
    }

    String get(const String &url) { return sendRequest(url, "GET"); }
    String post(const String &url, const String &payload) { return sendRequest(url, "POST", payload); }
    String put(const String &url, const String &payload) { return sendRequest(url, "PUT", payload); }
    String del(const String &url) { return sendRequest(url, "DELETE"); }
    String patch(const String &url, const String &payload) { return sendRequest(url, "PATCH", payload); }
};

#endif // ESP_HTTP_CLIENT_H
