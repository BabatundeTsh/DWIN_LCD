/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  SetReadRTC - read and write the panel's hardware RTC.
  Works on T5L panels equipped with an RTC chip.
  Registers are BCD, page 0: 0x10 = read, 0x9C = write.
  Layout: YY MM DD HH MM SS WK
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     9600
#define REG_RTC_READ  0x10
#define REG_RTC_WRITE 0x9C
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

static inline uint8_t bcd2dec(uint8_t b) { return (b >> 4) * 10 + (b & 0x0F); }
static inline uint8_t dec2bcd(uint8_t d) { return ((d / 10) << 4) | (d % 10); }

bool readRTC(uint8_t out[7]) {
  return dwin.readRegister(0x00, REG_RTC_READ, 7, out) == 7;
}

bool setRTC(uint8_t yy, uint8_t mm, uint8_t dd,
            uint8_t hh, uint8_t mi, uint8_t ss, uint8_t wk) {
  uint8_t buf[7] = {
    dec2bcd(yy), dec2bcd(mm), dec2bcd(dd),
    dec2bcd(hh), dec2bcd(mi), dec2bcd(ss), dec2bcd(wk)
  };
  return dwin.writeRegister(0x00, REG_RTC_WRITE, buf, 7);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);

  setRTC(26, 11, 19, 14, 30, 0, 4);    /* 2026-11-19 14:30:00 Thursday */
  delay(100);

  uint8_t t[7];
  if (readRTC(t)) {
    Serial.printf("RTC: 20%02d-%02d-%02d %02d:%02d:%02d wk=%d\n",
                  bcd2dec(t[0]), bcd2dec(t[1]), bcd2dec(t[2]),
                  bcd2dec(t[3]), bcd2dec(t[4]), bcd2dec(t[5]),
                  bcd2dec(t[6]));
  } else {
    Serial.println("RTC read failed (panel may lack an RTC chip)");
  }
}

void loop() { dwin.process(); }