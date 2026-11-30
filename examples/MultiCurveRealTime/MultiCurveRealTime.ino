/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  MultiCurveRealTime - plot 4 curves in REAL-TIME scroll mode
  using command 0x84.

  Panel setup (DGUS Tool):
    * Place 4 Curve controls in "Real-time" mode.
    * Curve 1 -> channel 0
    * Curve 2 -> channel 1
    * Curve 3 -> channel 2
    * Curve 4 -> channel 3
    * Set Y range per control (e.g. 0..1000).

  Each sample appends one point per channel via a 3-byte 0x84 frame
  { channel, vH, vL }. The panel scrolls automatically, so only
  ~10 bytes per channel per sample are sent.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           115200
#define CH_CURVE_1          0
#define CH_CURVE_2          1
#define CH_CURVE_3          2
#define CH_CURVE_4          3
#define SAMPLE_MS           100
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

/* ---------- Real-time 0x84 sender ---------- */
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = {
    channel,
    (uint8_t)(value >> 8),
    (uint8_t)(value & 0xFF)
  };
  dwin.sendFrame(0x84, payload, 3);
}

/* ---------- Signal generator: 4 visually distinct waves ---------- */
static uint16_t waveValue(uint8_t ch, float t) {
  switch (ch) {
    case 0: return (uint16_t)(512 + 400 * sinf(t * 2.0f));                  /* sine     */
    case 1: return (uint16_t)(512 + 400 * cosf(t * 2.0f));                  /* cosine   */
    case 2: return (uint16_t)(512 + 400 * sinf(t * 4.0f) * cosf(t * 0.5f)); /* envelope */
    default:
      return (uint16_t)(fmodf(t * 2.0f, 2.0f) < 1.0f ? 900 : 100);          /* square   */
  }
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  Serial.println("MultiCurveRealTime ready");
}

void loop() {
  dwin.process();

  static uint32_t last = 0;
  if (millis() - last >= SAMPLE_MS) {
    last = millis();
    float t = millis() * 0.001f;

    plotRealTime(CH_CURVE_1, waveValue(0, t));
    plotRealTime(CH_CURVE_2, waveValue(1, t));
    plotRealTime(CH_CURVE_3, waveValue(2, t));
    plotRealTime(CH_CURVE_4, waveValue(3, t));
  }
}