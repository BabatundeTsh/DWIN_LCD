
/*
  ===================================================
  Author - Babatunde Tsh
  ===================================================
*/


#include <DWIN_LCD.h>

DWIN_LCD dwin(Serial1);

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);
  dwin.begin(9600);
  dwin.setPage(0);
  delay(500);
  dwin.setPage(2);            // switch to page 2
}

void loop() {
  dwin.process();
  // Cycle pages every 3 seconds
  static uint32_t last = 0;
  static uint16_t page = 0;
  if (millis() - last > 3000) {
    last = millis();
    page = (page + 1) % 4;
    dwin.setPage(page);
  }
}