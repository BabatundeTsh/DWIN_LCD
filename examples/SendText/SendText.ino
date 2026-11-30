/*
===========================================================
Arthor - Babatunde Tunasha
===========================================================
  SendText - write text / numbers / floats / colored text to the DWIN panel.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         9600
#define VP_TEXT           0x2000
#define VP_NUMBER         0x2010
#define VP_FLOAT          0x2020
#define VP_COLORED_TEXT   0x2030
#define VP_COLORED_COLOR  0x3000
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setCRC(false);
  dwin.setBacklight(48);
  dwin.setPage(0);

  dwin.writeString (VP_TEXT,       "Hello DWIN!");
  dwin.writeNumber (VP_NUMBER,     12345);
  dwin.writeFloat  (VP_FLOAT,      3.14159f);
  dwin.writeStringColored(VP_COLORED_TEXT, VP_COLORED_COLOR,
                          "Colored", DWIN_GREEN);
}

void loop() {
  dwin.process();
  static uint32_t last = 0;
  if (millis() - last > 1000) {
    last = millis();
    char buf[24];
    snprintf(buf, sizeof(buf), "Millis: %lu", (unsigned long)millis());
    dwin.writeString(VP_TEXT, buf);
  }
}