/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  SDcardStreamImage - stream a JPEG from an SD card to the DWIN panel
  using the T5L JPEG streaming handshake.
*/

#include <SPI.h>
#include <SD.h>
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         115200
#define SD_CS             10
#define IMAGE_PATH        "/photo.jpg"
#define VP_JPEG_CTRL      0x5000    /* write 0x5AA5 to start */
#define VP_JPEG_LEN       0x5001    /* JPEG byte length     */
#define VP_JPEG_DATA      0x5002    /* first data word      */
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

bool streamJpegFromSD(const char *path) {
  File f = SD.open(path, FILE_READ);
  if (!f) { Serial.println("SD open failed"); return false; }

  uint32_t len = f.size();
  if (len == 0 || len > 0xFFFF) { f.close(); return false; }
  Serial.printf("Streaming %s (%lu bytes)\n", path, (unsigned long)len);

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

  if (!SD.begin(SD_CS)) {
    Serial.println("SD init failed");
    while (true) delay(1000);
  }
  dwin.setPage(0);
  streamJpegFromSD(IMAGE_PATH);
}

void loop() { dwin.process(); }