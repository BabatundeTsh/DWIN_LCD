/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  File: WriteReadRegister.ino

  WriteReadRegister - demonstrate control-register access with the
  library's `writeRegister()` and `readRegister()` helpers.

  Control registers live on page 0x00 (default). Unlike VP memory
  (0x82/0x83), registers are accessed with 0x80/0x81 and are used for
  system functions: backlight, buzzer, RTC, touch calibration, etc.

  This sketch:
    1. Sets the backlight to BACKLIGHT_LEVEL.
    2. Sets the buzzer to BUZZER_LEVEL and pulses it.
    3. Writes a fixed timestamp to the panel RTC (if present).
    4. Reads back all three and prints the results to Serial.

  Open Serial Monitor at 115200 baud to see the round-trip values.

  Panel setup (DGUS Tool):
    * Nothing to configure - these registers are built into every
      DGUS / T5L firmware.
    * Some panels without an RTC chip will return 0xFF for 0x10;
      that is expected and does not indicate a library failure.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           9600

/* Register page + addresses (page 0x00 = system control) */
#define REG_PAGE            0x00
#define REG_BACKLIGHT       0x01          /* 0 = off, 1..64 = brightness */
#define REG_BUZZER          0x02          /* 0 = off, 1..64 = duty       */
#define REG_RTC_READ        0x10          /* 7 BCD bytes: YY MM DD HH MM SS WK */
#define REG_RTC_WRITE       0x9C          /* same layout                 */

/* Values used in this demo */
#define BACKLIGHT_LEVEL     48
#define BUZZER_LEVEL        32
#define BUZZER_PULSE_MS     200

/* Timestamp to write (BCD, hex). Adjust if you want a live RTC. */
#define RTC_YY  0x26   /* 2026 */
#define RTC_MM  0x11   /* November */
#define RTC_DD  0x21   /* 21st */
#define RTC_HH  0x12   /* 12:00:00 */
#define RTC_MI  0x00
#define RTC_SS  0x00
#define RTC_WK  0x05   /* Friday */
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

/* ---------- Helpers ---------- */
static void printBytes(const char *label, const uint8_t *buf, uint8_t n) {
  Serial.print(label);
  for (uint8_t i = 0; i < n; i++) {
    Serial.print(" 0x");
    if (buf[i] < 0x10) Serial.print('0');
    Serial.print(buf[i], HEX);
  }
  Serial.println();
}

static inline uint8_t bcd2dec(uint8_t b) { return (b >> 4) * 10 + (b & 0x0F); }

/* ---------- Tests ---------- */
static bool testBacklight() {
  Serial.println("--- Backlight ---");

  bool ok = dwin.writeRegister(REG_PAGE, REG_BACKLIGHT, (uint8_t)BACKLIGHT_LEVEL);
  Serial.print("writeRegister(backlight = ");
  Serial.print(BACKLIGHT_LEVEL);
  Serial.print(") -> ");
  Serial.println(ok ? "OK" : "FAILED");

  uint8_t val = 0;
  uint8_t n   = dwin.readRegister(REG_PAGE, REG_BACKLIGHT, 1, &val);
  if (n == 1) {
    Serial.print("readRegister(backlight) = ");
    Serial.println(val);
    return (val == BACKLIGHT_LEVEL);
  }
  Serial.println("readRegister(backlight) -> FAILED");
  return false;
}

static bool testBuzzer() {
  Serial.println("--- Buzzer ---");

  bool ok = dwin.writeRegister(REG_PAGE, REG_BUZZER, (uint8_t)BUZZER_LEVEL);
  Serial.print("writeRegister(buzzer = ");
  Serial.print(BUZZER_LEVEL);
  Serial.print(") -> ");
  Serial.println(ok ? "OK" : "FAILED");

  delay(BUZZER_PULSE_MS);
  dwin.writeRegister(REG_PAGE, REG_BUZZER, (uint8_t)0);  /* silence */

  uint8_t val = 0;
  uint8_t n   = dwin.readRegister(REG_PAGE, REG_BUZZER, 1, &val);
  if (n == 1) {
    Serial.print("readRegister(buzzer) = ");
    Serial.println(val);
    return true;
  }
  Serial.println("readRegister(buzzer) -> FAILED");
  return false;
}

static bool testMultiByteWrite() {
  Serial.println("--- Multi-byte RTC write ---");

  /* Write the 7-byte RTC block in a single writeRegister() call */
  uint8_t rtcW[7] = { RTC_YY, RTC_MM, RTC_DD, RTC_HH, RTC_MI, RTC_SS, RTC_WK };
  bool ok = dwin.writeRegister(REG_PAGE, REG_RTC_WRITE, rtcW, 7);
  Serial.print("writeRegister(RTC, 7 bytes) -> ");
  Serial.println(ok ? "OK" : "FAILED");
  return ok;
}

static bool testMultiByteRead() {
  Serial.println("--- Multi-byte RTC read ---");

  uint8_t rtcR[7] = {0};
  uint8_t n = dwin.readRegister(REG_PAGE, REG_RTC_READ, 7, rtcR);
  Serial.print("readRegister(RTC) bytes read = ");
  Serial.println(n);

  if (n != 7) {
    Serial.println("RTC read failed (panel may lack an RTC chip)");
    return false;
  }
  printBytes("RTC raw:", rtcR, 7);

  Serial.print("Decoded: 20");
  Serial.print(bcd2dec(rtcR[0])); Serial.print('-');
  if (bcd2dec(rtcR[1]) < 10) Serial.print('0');
  Serial.print(bcd2dec(rtcR[1])); Serial.print('-');
  if (bcd2dec(rtcR[2]) < 10) Serial.print('0');
  Serial.print(bcd2dec(rtcR[2])); Serial.print(' ');
  if (bcd2dec(rtcR[3]) < 10) Serial.print('0');
  Serial.print(bcd2dec(rtcR[3])); Serial.print(':');
  if (bcd2dec(rtcR[4]) < 10) Serial.print('0');
  Serial.print(bcd2dec(rtcR[4])); Serial.print(':');
  if (bcd2dec(rtcR[5]) < 10) Serial.print('0');
  Serial.print(bcd2dec(rtcR[5])); Serial.print("  wk=");
  Serial.println(bcd2dec(rtcR[6]));
  return true;
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setCRC(false);              /* set true if your panel requires CRC */
  dwin.setPage(0);

  Serial.println();
  Serial.println("=== WriteReadRegister demo ===");

  bool ok_backlight = testBacklight();
  bool ok_buzzer    = testBuzzer();
  bool ok_rtc_w     = testMultiByteWrite();
  bool ok_rtc_r     = testMultiByteRead();

  Serial.println("=== Summary ===");
  Serial.print("Backlight : "); Serial.println(ok_backlight ? "PASS" : "FAIL");
  Serial.print("Buzzer    : "); Serial.println(ok_buzzer    ? "PASS" : "FAIL");
  Serial.print("RTC write : "); Serial.println(ok_rtc_w     ? "PASS" : "FAIL");
  Serial.print("RTC read  : "); Serial.println(ok_rtc_r     ? "PASS" : "FAIL");
  Serial.println("Setup complete - entering idle loop.");
}

void loop() {
  dwin.process();

  /* Optional: heartbeat every 10 s that re-verifies the backlight */
  static uint32_t last = 0;
  if (millis() - last > 10000) {
    last = millis();

    uint8_t val = 0;
    if (dwin.readRegister(REG_PAGE, REG_BACKLIGHT, 1, &val) == 1) {
      Serial.print("Heartbeat: backlight = ");
      Serial.println(val);
    } else {
      Serial.println("Heartbeat: backlight read FAILED");
    }
  }
}