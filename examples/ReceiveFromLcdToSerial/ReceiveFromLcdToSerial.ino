/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  ReceiveFromLcdToSerial - forward every touch event from the panel to Serial.
  Mark the touch control's VP as "Upload" in DGUS Tool.
*/
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL  Serial1
#define DWIN_BAUD    9600
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void onTouch(uint16_t vp, uint16_t value) {
  Serial.print("Touch VP=0x");
  Serial.print(vp, HEX);
  Serial.print("  value=");
  Serial.println(value);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.attachTouchCallback(onTouch);
  dwin.setBacklight(48);
  dwin.setPage(0);
  Serial.println("Listening for DWIN touches...");
}

void loop() {
  dwin.process();
}