/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  StreamFromServerTinyGSM - fetch a JPEG over a cellular link
  (SIM800 / SIM7000 etc.) using TinyGSM and forward it to DWIN.
*/
#define TINY_GSM_MODEM_SIM800
#include <TinyGsmClient.h>
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         921600
#define MODEM_SERIAL      Serial2
const char *APN         = "internet";
const char *HOST        = "your.server.com";
const int   PORT        = 80;
const char *PATH        = "/dwin/image.php?id=1";
#define VP_JPEG_CTRL      0x5000
#define VP_JPEG_LEN       0x5001
#define VP_JPEG_DATA      0x5002
#define MAX_JPEG_BYTES    (200 * 1024)
#define REFRESH_MS        2000
/* ====================================================================== */

TinyGsm    modem(MODEM_SERIAL);
TinyGsmClient client(modem);
DWIN_LCD   dwin(DWIN_SERIAL);

void sendJpeg(const uint8_t *jpg, size_t len) {
  if (len == 0) return;
  dwin.writeVP(VP_JPEG_CTRL, 0x5AA5);
  dwin.writeVP(VP_JPEG_LEN,  (uint16_t)(len > 0xFFFF ? 0xFFFF : len));
  uint16_t vp = VP_JPEG_DATA;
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
    vp += wc; off += chunk;
  }
}

void fetchAndShow() {
  if (!client.connect(HOST, PORT)) { Serial.println("connect fail"); return; }
  client.print(String("GET ") + PATH + " HTTP/1.1\r\n" +
               "Host: " + HOST + "\r\n" +
               "Connection: close\r\n\r\n");

  /* skip headers */
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  uint8_t *buf = (uint8_t *)malloc(MAX_JPEG_BYTES);
  if (!buf) { client.stop(); return; }
  size_t n = 0;
  uint32_t t0 = millis();
  while (client.connected() && n < MAX_JPEG_BYTES && millis() - t0 < 8000) {
    int avail = client.available();
    if (avail > 0) {
      int r = client.read(buf + n, avail);
      if (r > 0) n += r;
    }
  }
  client.stop();
  if (n > 100) sendJpeg(buf, n);
  free(buf);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  MODEM_SERIAL.begin(115200);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);

  Serial.println("Restarting modem...");
  modem.restart();
  Serial.println("GPRS connect...");
  if (!modem.gprsConnect(APN, "", "")) {
    Serial.println("GPRS failed");
  }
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