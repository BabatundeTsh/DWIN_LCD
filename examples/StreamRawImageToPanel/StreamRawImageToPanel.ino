/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================

Streams a raw RGB565 .bin file from SD into the image VP.
 This is the fastest path for large images
*/

#include <SPI.h>
#include <SD.h>
#include <DWIN_LCD.h>

#define SD_CS 10
DWIN_LCD dwin(Serial1);
const uint16_t VP_IMAGE = 0x4000;

bool streamRaw(const char *path) {
  File f = SD.open(path, FILE_READ);
  if (!f) return false;
  uint16_t vp = VP_IMAGE;
  uint8_t buf[240];
  while (f.available()) {
    size_t n = f.read(buf, sizeof(buf));
    if (n == 0) break;
    uint16_t words[120];
    uint16_t wc = n / 2;
    for (uint16_t i = 0; i < wc; i++)
      words[i] = ((uint16_t)buf[i * 2] << 8) | buf[i * 2 + 1]; // big-endian RGB565
    dwin.writeVP(vp, words, wc);
    vp += wc;
  }
  f.close();
  return true;
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200);
  dwin.begin(115200);
  SD.begin(SD_CS);
  dwin.setPage(0);
  streamRaw("/image.bin");
}

void loop() { dwin.process(); }