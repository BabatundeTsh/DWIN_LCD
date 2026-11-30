/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================


  IconAnimation - play/stop an animation icon.
  The animation control occupies two VPs (VP and VP+1).
  The stop icon is stored at description-pointer + 0x06.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     9600
#define VP_ANIM       0x1100
#define DESC_PTR      0x5000
#define DESC_STOP     (DESC_PTR + 0x06)
#define STOP_ICON     2
#define TOGGLE_MS     4000
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void startAnimation() {
  dwin.writeVP(VP_ANIM, 0x0001);
}

void stopAnimation(uint16_t stopIcon) {
  dwin.writeVP(VP_ANIM, 0x0000);
  dwin.writeVP(DESC_STOP, stopIcon);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  startAnimation();
}

void loop() {
  dwin.process();
  static uint32_t last = 0;
  static bool running = true;
  if (millis() - last > TOGGLE_MS) {
    last = millis();
    running = !running;
    if (running) startAnimation();
    else         stopAnimation(STOP_ICON);
    Serial.print("Animation "); Serial.println(running ? "ON" : "OFF");
  }
}