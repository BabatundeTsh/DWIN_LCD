/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================
  
  BuzzerLoudness - control the panel buzzer / loudness.
  Page 0, register 0x02 = duty (0=off, 1..64=volume).
*/
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     9600
#define REG_BUZZER    0x02
#define CYCLE_MS      5000
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void beep(uint8_t duty, uint16_t ms) {
  dwin.writeRegister(0x00, REG_BUZZER, duty);
  delay(ms);
  dwin.writeRegister(0x00, REG_BUZZER, 0);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  beep(32, 200);
}

void loop() {
  dwin.process();
  static uint32_t last = 0;
  if (millis() - last > CYCLE_MS) {
    last = millis();
    Serial.println("Buzzer ramp 8..64");
    for (uint8_t d = 8; d <= 64; d += 8) {
      dwin.writeRegister(0x00, REG_BUZZER, d);
      delay(150);
    }
    dwin.writeRegister(0x00, REG_BUZZER, 0);
  }
}