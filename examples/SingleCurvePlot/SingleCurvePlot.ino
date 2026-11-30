/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  SingleCurvePlot - plot a single curve.
  Two modes:
    A) STATIC / buffer mode   -> DWIN_Curve with autoRedraw=true
    B) REAL-TIME scroll mode  -> command 0x84 to the curve CHANNEL
  Set CURVE_MODE below.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           115200
#define CURVE_MODE          1               /* 0 = static, 1 = real-time */
#define VP_CURVE_DATA       0x4000          /* static mode: data VP block */
#define CURVE_CHANNEL       0               /* real-time mode: channel 0..7 */
#define CURVE_POINTS        100
#define SAMPLE_MS           100
/* ====================================================================== */

DWIN_LCD   dwin(DWIN_SERIAL);
DWIN_Curve curve(dwin, VP_CURVE_DATA, CURVE_POINTS);

/* ---------- Real-time 0x84 sender (CORRECTED) ---------- */
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = {
    channel,
    (uint8_t)(value >> 8),
    (uint8_t)(value & 0xFF)
  };
  dwin.sendFrame(0x84, payload, 3);
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);

  curve.begin();
  curve.setAutoRedraw(CURVE_MODE == 0);
}

void loop() {
  dwin.process();

  static uint32_t last = 0;
  if (millis() - last >= SAMPLE_MS) {
    last = millis();
    uint16_t v = (uint16_t)(512 + 400 * sinf(millis() * 0.002f));

    if (CURVE_MODE == 0) curve.push(v);
    else                 plotRealTime(CURVE_CHANNEL, v);
  }
}