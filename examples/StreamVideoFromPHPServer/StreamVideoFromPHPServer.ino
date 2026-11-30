/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================
  
  StreamVideoFromPHPServer - consume a multipart MJPEG stream from PHP
  and forward each JPEG frame to the DWIN panel.

  Requires PHP server running mjpeg.php (see server section).
*/
#include <WiFi.h>
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         921600
const char *SSID       = "YOUR_SSID";
const char *PASS       = "YOUR_PASS";
const char *HOST       = "192.168.1.50";
const int   PORT       = 80;
const char *STREAM_URL = "/dwin/mjpeg.php";
#define VP_JPEG_CTRL      0x5000
#define VP_JPEG_LEN       0x5001
#define VP_JPEG_DATA      0x5002
#define MAX_FRAME_BYTES   (200 * 1024)
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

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

void streamMjpeg() {
  WiFiClient client;
  if (!client.connect(HOST, PORT)) {
    Serial.println("connect failed");
    return;
  }
  client.print(String("GET ") + STREAM_URL + " HTTP/1.1\r\n" +
               "Host: " + HOST + "\r\n" +
               "Connection: keep-alive\r\n\r\n");

  /* skip headers */
  uint32_t t0 = millis();
  while (client.connected() && millis() - t0 < 5000) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  uint8_t *frame = (uint8_t *)malloc(MAX_FRAME_BYTES);
  if (!frame) { client.stop(); return; }

  Serial.println("MJPEG stream open");
  while (client.connected()) {
    /* find SOI marker FF D8 */
    int b1 = -1, b2 = -1;
    while (client.available() || client.connected()) {
      if (!client.available()) { delay(1); continue; }
      b1 = b2;
      b2 = client.read();
      if (b1 == 0xFF && b2 == 0xD8) break;
    }
    if (b1 != 0xFF || b2 != 0xD8) break;

    size_t n = 0;
    frame[n++] = 0xFF;
    frame[n++] = 0xD8;

    while (client.available() || client.connected()) {
      if (!client.available()) { delay(1); continue; }
      int b = client.read();
      if (b < 0) break;
      if (n < MAX_FRAME_BYTES) frame[n++] = (uint8_t)b;
      if (n >= 2 && frame[n - 2] == 0xFF && frame[n - 1] == 0xD9) break;
    }
    if (n > 100) sendJpeg(frame, n);
  }
  free(frame);
  client.stop();
  Serial.println("Stream ended");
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
  streamMjpeg();               /* blocking while stream is alive */
  delay(500);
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

//////////////////////////////////////////////////////////////////////////////////////////

upload.php — receive frames from a camera/phone

<?php
// upload.php — POST a JPEG frame; keeps only the last 30 frames
$dir = __DIR__ . '/frames';
if (!is_dir($dir)) @mkdir($dir, 0777, true);

if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_FILES['frame'])) {
    $tmp = $_FILES['frame']['tmp_name'];
    if (is_uploaded_file($tmp) && @exif_imagetype($tmp) === IMAGETYPE_JPEG) {
        $name = sprintf('%s/f%010d.jpg', $dir, (int)round(microtime(true) * 1000));
        if (move_uploaded_file($tmp, $name)) {
            $files = glob($dir . '/*.jpg');
            sort($files);
            while (count($files) > 30) { @unlink(array_shift($files)); }
            header('Content-Type: text/plain');
            echo "OK";
            exit;
        }
    }
}
http_response_code(400);
echo "Bad request";


//////////////////////////////////////////////////////////////////////////////
frames_cleanup.php (optional cron helper)

php
<?php
// frames_cleanup.php — run from cron to delete frames older than 60s
$dir = __DIR__ . '/frames';
$now = time();
foreach (glob($dir . '/*.jpg') as $f) {
    if ($now - filemtime($f) > 60) @unlink($f);
}

/////////////////////////////////////////////////////////////////////////////
stream_mp4_proxy.php (optional) — if you prefer MP4/HTTP instead of MJPEG

DWIN T5L panels do not decode MP4 over UART. 
The only supported path for “video” is a sequence of JPEG frames streamed into the JPEG VPs (as shown in examples 12, 13, 20).
If your source is MP4, transcode it to JPEG frames on the server with ffmpeg and expose them through mjpeg.php:


# Convert an MP4 to JPEG frames feeding mjpeg.php
ffmpeg -i input.mp4 -vf fps=10 -q:v 5 /var/www/html/dwin/frames/f%06d.jpg

*/

