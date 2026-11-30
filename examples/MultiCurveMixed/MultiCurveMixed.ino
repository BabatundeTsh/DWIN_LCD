/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  MultiCurveMixed - 2 curves in STATIC/buffer mode (DWIN_Curve) plus
  2 curves in REAL-TIME scroll mode (0x84) side by side.

  Panel setup (DGUS Tool):
    * Curve 1 -> "Buffer"    mode, data source VP_CURVE_STATIC_1 (100 words)
    * Curve 2 -> "Buffer"    mode, data source VP_CURVE_STATIC_2 (100 words)
    * Curve 3 -> "Real-time" mode, channel CH_CURVE_RT_1
    * Curve 4 -> "Real-time" mode, channel CH_CURVE_RT_2

  Baud is 921600 because each sample redraws two 100-point windows
  (2 × 200 bytes) on top of the two real-time points.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           921600
#define VP_CURVE_STATIC_1   0x4000          /* static curve 1 data VP */
#define VP_CURVE_STATIC_2   0x4100          /* static curve 2 data VP */
#define CH_CURVE_RT_1       0               /* real-time curve 3 ch   */
#define CH_CURVE_RT_2       1               /* real-time curve 4 ch   */
#define CURVE_POINTS        100
#define SAMPLE_MS           100
/* ====================================================================== */

DWIN_LCD   dwin(DWIN_SERIAL);
DWIN_Curve curveS1(dwin, VP_CURVE_STATIC_1, CURVE_POINTS);
DWIN_Curve curveS2(dwin, VP_CURVE_STATIC_2, CURVE_POINTS);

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
    case 0: return (uint16_t)(512 + 400 * sinf(t * 2.0f));                  /* static 1 */
    case 1: return (uint16_t)(512 + 400 * cosf(t * 2.0f));                  /* static 2 */
    case 2: return (uint16_t)(512 + 400 * sinf(t * 4.0f) * cosf(t * 0.5f)); /* rt 3     */
    default:
      return (uint16_t)(fmodf(t * 2.0f, 2.0f) < 1.0f ? 900 : 100);          /* rt 4     */
  }
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);

  curveS1.begin();
  curveS2.begin();
  curveS1.setAutoRedraw(true);
  curveS2.setAutoRedraw(true);

  Serial.println("MultiCurveMixed ready");
}

void loop() {
  dwin.process();

  static uint32_t last = 0;
  if (millis() - last >= SAMPLE_MS) {
    last = millis();
    float t = millis() * 0.001f;

    /* Static (buffer) channels */
    curveS1.push(waveValue(0, t));
    curveS2.push(waveValue(1, t));

    /* Real-time scroll channels */
    plotRealTime(CH_CURVE_RT_1, waveValue(2, t));
    plotRealTime(CH_CURVE_RT_2, waveValue(3, t));
  }
}