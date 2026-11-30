/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  ShowIcon - select an icon by index in an ICL group.
  VP receives the icon index (0..N-1).
*/
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     9600
#define VP_ICON       0x1000
#define ICON_COUNT    4
#define CYCLE_MS      1000
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void showIcon(uint16_t index) { dwin.writeVP(VP_ICON, index); }

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  showIcon(0);
}

void loop() {
  dwin.process();
  static uint32_t last = 0;
  static uint16_t icon = 0;
  if (millis() - last > CYCLE_MS) {
    last = millis();
    showIcon(icon);
    icon = (icon + 1) % ICON_COUNT;
  }
}