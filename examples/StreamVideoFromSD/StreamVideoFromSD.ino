/*
  ===================================================
  Author - Babatunde Tsh
  ===================================================

  StreamVideoFromSD - play a sequence of JPEG frames from SD as video.
  Frames expected as /vid/f0000.jpg, f0001.jpg, ...
  Use a fast SD card and high baud for usable frame rates.
*/

#include <SPI.h>
#include <SD.h>
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         921600
#define SD_CS             10
#define VID_DIR           "/vid"
#define MAX_FRAMES        10000
#define FRAME_DELAY_MS    33           /* ~30 fps */
#define VP_JPEG_CTRL      0x5000
#define VP_JPEG_LEN       0x5001
#define VP_JPEG_DATA      0x5002
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

bool streamJpegFile(const char *path) {
  File f = SD.open(path, FILE_READ);
  if (!f) return false;
  uint32_t len = f.size();
  if (len == 0 || len > 0xFFFF) { f.close(); return false; }

  dwin.writeVP(VP_JPEG_CTRL, 0x5AA5);
  dwin.writeVP(VP_JPEG_LEN,  (uint16_t)len);

  uint8_t  buf[240];
  uint16_t vp = VP_JPEG_DATA;
  while (f.available()) {
    int n = f.read(buf, sizeof(buf));
    if (n <= 0) break;
    uint16_t words[120];
    uint16_t wc = (uint16_t)((n + 1) / 2);
    for (uint16_t i = 0; i < wc; i++) {
      uint8_t lo = buf[i * 2];
      uint8_t hi = (i * 2 + 1 < (uint16_t)n) ? buf[i * 2 + 1] : 0;
      words[i] = ((uint16_t)hi << 8) | lo;
    }
    dwin.writeVP(vp, words, wc);
    vp += wc;
  }
  f.close();
  return true;
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  if (!SD.begin(SD_CS)) { Serial.println("SD fail"); while (true) delay(1000); }
  dwin.setPage(0);
  Serial.println("SD video ready");
}

void loop() {
  dwin.process();
  static uint16_t frame = 0;
  char path[24];
  snprintf(path, sizeof(path), VID_DIR "/f%04u.jpg", frame);

  if (!streamJpegFile(path)) {
    if (frame == 0) {
      Serial.println("No frames found - check SD layout");
      delay(1000);
    }
    frame = 0;                    /* loop back to start */
  } else {
    frame = (frame + 1) % MAX_FRAMES;
    delay(FRAME_DELAY_MS);
  }
}