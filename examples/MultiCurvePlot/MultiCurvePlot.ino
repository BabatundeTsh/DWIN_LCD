/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  MultiCurvePlot - plot 4 curves in one sketch.
  Two modes (selected by CURVE_MODE):
    A) STATIC / buffer mode   -> 4 x DWIN_Curve with autoRedraw=true
    B) REAL-TIME scroll mode  -> command 0x84 to channels 0..3
  All 4 curves share the same mode so the panel config is symmetrical.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           115200
#define CURVE_MODE          1               /* 0 = static, 1 = real-time */

/* Static mode: one data VP block per curve (CURVE_POINTS words each) */
#define VP_CURVE_1          0x4000
#define VP_CURVE_2          0x4100
#define VP_CURVE_3          0x4200
#define VP_CURVE_4          0x4300

/* Real-time mode: one channel per curve (0..7) */
#define CH_CURVE_1          0
#define CH_CURVE_2          1
#define CH_CURVE_3          2
#define CH_CURVE_4          3

#define CURVE_POINTS        100
#define SAMPLE_MS           100
/* ====================================================================== */

DWIN_LCD   dwin(DWIN_SERIAL);
DWIN_Curve curve1(dwin, VP_CURVE_1, CURVE_POINTS);
DWIN_Curve curve2(dwin, VP_CURVE_2, CURVE_POINTS);
DWIN_Curve curve3(dwin, VP_CURVE_3, CURVE_POINTS);
DWIN_Curve curve4(dwin, VP_CURVE_4, CURVE_POINTS);

/* ---------- Real-time 0x84 sender (CORRECTED) ---------- */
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
    case 0: return (uint16_t)(512 + 400 * sinf(t * 2.0f));                    /* sine     */
    case 1: return (uint16_t)(512 + 400 * cosf(t * 2.0f));                    /* cosine   */
    case 2: return (uint16_t)(512 + 400 * sinf(t * 4.0f) * cosf(t * 0.5f));   /* envelope */
    default:
      return (uint16_t)(fmodf(t * 2.0f, 2.0f) < 1.0f ? 900 : 100);            /* square   */
  }
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);

  curve1.begin();
  curve2.begin();
  curve3.begin();
  curve4.begin();

  curve1.setAutoRedraw(CURVE_MODE == 0);
  curve2.setAutoRedraw(CURVE_MODE == 0);
  curve3.setAutoRedraw(CURVE_MODE == 0);
  curve4.setAutoRedraw(CURVE_MODE == 0);

  Serial.println("MultiCurvePlot ready");
}

void loop() {
  dwin.process();

  static uint32_t last = 0;
  if (millis() - last >= SAMPLE_MS) {
    last = millis();
    float t = millis() * 0.001f;

    uint16_t v1 = waveValue(0, t);
    uint16_t v2 = waveValue(1, t);
    uint16_t v3 = waveValue(2, t);
    uint16_t v4 = waveValue(3, t);

    if (CURVE_MODE == 0) {
      /* Static / buffer mode: push into each rolling window */
      curve1.push(v1);
      curve2.push(v2);
      curve3.push(v3);
      curve4.push(v4);
    } else {
      /* Real-time scroll mode: one 0x84 frame per channel per sample */
      plotRealTime(CH_CURVE_1, v1);
      plotRealTime(CH_CURVE_2, v2);
      plotRealTime(CH_CURVE_3, v3);
      plotRealTime(CH_CURVE_4, v4);
    }
  }
}