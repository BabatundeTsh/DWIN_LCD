/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  StreamFromServerESP32 - fetch a JPEG from an HTTP server and forward
  it to the DWIN JPEG streaming VPs.
*/
#include <WiFi.h>
#include <HTTPClient.h>
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         921600
const char *SSID       = "YOUR_SSID";
const char *PASS       = "YOUR_PASS";
const char *IMG_URL    = "http://192.168.1.50/dwin/image.php?id=1";
#define VP_JPEG_CTRL      0x5000
#define VP_JPEG_LEN       0x5001
#define VP_JPEG_DATA      0x5002
#define MAX_JPEG_BYTES    (200 * 1024)
#define REFRESH_MS        1000
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void sendJpeg(const uint8_t *jpg, size_t len) {
  if (len == 0) return;
  dwin.writeVP(VP_JPEG_CTRL, 0x5AA5);
  dwin.writeVP(VP_JPEG_LEN,  (uint16_t)(len > 0xFFFF ? 0xFFFF : len));

  uint16_t vp  = VP_JPEG_DATA;
  size_t   off = 0;
  while (off < len) {
    size_t chunk = (len - off > 240) ? 240 : (len - off);
    uint16_t words[120];
    uint16_t wc = (uint16_t)((chunk + 1) / 2);
    for (uint16_t i = 0; i < wc; i++) {
      uint8_t lo = jpg[off + i * 2];
      uint8_t hi = (off + i * 2 + 1 < len) ? jpg[off + i * 2 + 1] : 0;
      words[i] = ((uint16_t)hi << 8) | lo;
    }
    dwin.writeVP(vp, words, wc);
    vp  += wc;
    off += chunk;
  }
}

void fetchAndShow() {
  HTTPClient http;
  http.begin(IMG_URL);
  int code = http.GET();
  if (code != 200) {
    Serial.printf("HTTP %d\n", code);
    http.end();
    return;
  }
  WiFiClient *stream = http.getStreamPtr();
  int contentLen = http.getSize();

  if (contentLen > 0 && contentLen < MAX_JPEG_BYTES) {
    uint8_t *buf = (uint8_t *)malloc(contentLen);
    if (buf) {
      uint32_t t0 = millis();
      size_t   rd = 0;
      while (rd < (size_t)contentLen && millis() - t0 < 8000) {
        if (stream->available()) {
          int r = stream->read(buf + rd, contentLen - rd);
          if (r > 0) rd += r;
        }
      }
      if (rd == (size_t)contentLen) sendJpeg(buf, rd);
      free(buf);
    }
  } else {
    /* Chunked / unknown length: read into a rolling buffer */
    static uint8_t *buf = nullptr;
    static size_t   cap = 0;
    if (!buf) { cap = MAX_JPEG_BYTES; buf = (uint8_t *)malloc(cap); }
    size_t n = 0;
    uint32_t t0 = millis();
    while (stream->connected() && millis() - t0 < 8000) {
      int avail = stream->available();
      if (avail > 0 && n + avail < cap) {
        int r = stream->read(buf + n, avail);
        if (r > 0) n += r;
      } else if (avail <= 0 && !stream->connected()) break;
    }
    if (n > 100) sendJpeg(buf, n);
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);

  WiFi.begin(SSID, PASS);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(" connected");
}

void loop() {
  dwin.process();
  static uint32_t last = 0;
  if (millis() - last > REFRESH_MS) {
    last = millis();
    fetchAndShow();
  }
}

/*

PHP server files
image.php — serve a single JPEG
Place these in /var/www/html/dwin/ (or any web-accessible directory).

<?php
// image.php?id=N — serve a single JPEG by ID
$id   = isset($_GET['id']) ? (int)$_GET['id'] : 1;
$file = __DIR__ . "/images/img{$id}.jpg";
if (!is_file($file)) { http_response_code(404); exit; }
header('Content-Type: image/jpeg');
header('Content-Length: ' . filesize($file));
header('Cache-Control: no-cache');
readfile($file);

*/