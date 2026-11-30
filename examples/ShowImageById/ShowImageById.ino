/*


  ===================================================
  Author - Babatunde Tunasha
  ===================================================
  
  ShowImageById - display a pre-loaded ICL image by ID.
  VP 0x0084 = 0x5A01, VP 0x0085 = image ID.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     9600
#define IMAGE_COUNT   5
#define CYCLE_MS      2000
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void showImage(uint16_t imageId) {
  uint16_t payload[2] = { 0x5A01, imageId };
  dwin.writeVP(0x0084, payload, 2);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  delay(300);
  showImage(1);
}

void loop() {
  dwin.process();
  static uint32_t last = 0;
  static uint16_t id = 1;
  if (millis() - last > CYCLE_MS) {
    last = millis();
    showImage(id);
    Serial.print("Image ID "); Serial.println(id);
    id = (id % IMAGE_COUNT) + 1;
  }
}