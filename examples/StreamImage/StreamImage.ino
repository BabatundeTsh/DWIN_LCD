/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================
  
  StreamImage - procedurally generate an RGB565 image and push it into
  an Image Display VP block (must be configured as RGB565 in DGUS).
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     921600
#define VP_IMAGE      0x4000
#define IMG_WIDTH     160
#define IMG_HEIGHT    120
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void drawTestPattern() {
  uint16_t row[IMG_WIDTH];
  for (uint16_t y = 0; y < IMG_HEIGHT; y++) {
    for (uint16_t x = 0; x < IMG_WIDTH; x++) {
      uint8_t r = (uint8_t)((x * 255) / IMG_WIDTH);
      uint8_t g = (uint8_t)((y * 255) / IMG_HEIGHT);
      uint8_t b = (uint8_t)(((x + y) * 255) / (IMG_WIDTH + IMG_HEIGHT));
      row[x] = DWIN_RGB565(r, g, b);
    }
    dwin.writeVP((uint16_t)(VP_IMAGE + y * IMG_WIDTH), row, IMG_WIDTH);
  }
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  Serial.println("Drawing test pattern...");
  drawTestPattern();
  Serial.println("Done");
}

void loop() { dwin.process(); }