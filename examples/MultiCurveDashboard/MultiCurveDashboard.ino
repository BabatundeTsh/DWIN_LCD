/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  MultiCurveDashboard - 4 static curves + live text labels + color cues.

  Panel setup (DGUS Tool):
    Curve data VPs  : VP_CURVE_1..4          (100 words each, 16-bit R/W)
    Label text VPs  : VP_LABEL_TEXT_1..4     (16 words, ASCII)
    Label color VPs : VP_LABEL_COLOR_1..4    (1 word, RGB565, bound to each
                                              Text Display's color source)
    Y-min VPs       : VP_YMIN_1..4           (1 word)
    Y-max VPs       : VP_YMAX_1..4           (1 word)

  Curve line colors are static; label colors change at runtime to echo
  each channel's current value band (green = mid, red = out-of-band).
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           921600

/* Curve data VPs */
#define VP_CURVE_1          0x4000
#define VP_CURVE_2          0x4100
#define VP_CURVE_3          0x4200
#define VP_CURVE_4          0x4300

/* Label text VPs (16 words each = 32 ASCII chars) */
#define VP_LABEL_TEXT_1     0x5100
#define VP_LABEL_TEXT_2     0x5110
#define VP_LABEL_TEXT_3     0x5120
#define VP_LABEL_TEXT_4     0x5130

/* Label color VPs (RGB565) */
#define VP_LABEL_COLOR_1    0x5000
#define VP_LABEL_COLOR_2    0x5001
#define VP_LABEL_COLOR_3    0x5002
#define VP_LABEL_COLOR_4    0x5003

/* Axis range VPs */
#define VP_YMIN_1           0x5200
#define VP_YMIN_2           0x5201
#define VP_YMIN_3           0x5202
#define VP_YMIN_4           0x5203
#define VP_YMAX_1           0x5210
#define VP_YMAX_2           0x5211
#define VP_YMAX_3           0x5212
#define VP_YMAX_4           0x5213

#define CURVE_POINTS        100
#define SAMPLE_MS           250
/* ====================================================================== */

DWIN_LCD   dwin(DWIN_SERIAL);
DWIN_Curve curve1(dwin, VP_CURVE_1, CURVE_POINTS);
DWIN_Curve curve2(dwin, VP_CURVE_2, CURVE_POINTS);
DWIN_Curve curve3(dwin, VP_CURVE_3, CURVE_POINTS);
DWIN_Curve curve4(dwin, VP_CURVE_4, CURVE_POINTS);

/* ---------- Signal generator: 4 visually distinct waves ---------- */
static uint16_t waveValue(uint8_t ch, float t) {
  switch (ch) {
    case 0: return (uint16_t)(512 + 400 * sinf(t * 2.0f));
    case 1: return (uint16_t)(512 + 400 * cosf(t * 2.0f));
    case 2: return (uint16_t)(512 + 400 * sinf(t * 4.0f) * cosf(t * 0.5f));
    default:
      return (uint16_t)(fmodf(t * 2.0f, 2.0f) < 1.0f ? 900 : 100);
  }
}

/* GREEN when the value is inside the mid band, RED otherwise */
static uint16_t bandColor(uint16_t v) {
  return (v > 200 && v < 800) ? DWIN_GREEN : DWIN_RED;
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
  curve1.setAutoRedraw(true);
  curve2.setAutoRedraw(true);
  curve3.setAutoRedraw(true);
  curve4.setAutoRedraw(true);

  /* Axis ranges */
  dwin.curveSetRange(VP_YMIN_1, VP_YMAX_1, 0, 1000);
  dwin.curveSetRange(VP_YMIN_2, VP_YMAX_2, 0, 1000);
  dwin.curveSetRange(VP_YMIN_3, VP_YMAX_3, 0, 1000);
  dwin.curveSetRange(VP_YMIN_4, VP_YMAX_4, 0, 1000);

  /* Initial labels */
  dwin.writeString(VP_LABEL_TEXT_1, "C1: ----");
  dwin.writeString(VP_LABEL_TEXT_2, "C2: ----");
  dwin.writeString(VP_LABEL_TEXT_3, "C3: ----");
  dwin.writeString(VP_LABEL_TEXT_4, "C4: ----");

  /* Initial colors */
  dwin.setTextColor(VP_LABEL_COLOR_1, DWIN_WHITE);
  dwin.setTextColor(VP_LABEL_COLOR_2, DWIN_WHITE);
  dwin.setTextColor(VP_LABEL_COLOR_3, DWIN_WHITE);
  dwin.setTextColor(VP_LABEL_COLOR_4, DWIN_WHITE);

  Serial.println("MultiCurveDashboard ready");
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

    /* Push into static curves */
    curve1.push(v1);
    curve2.push(v2);
    curve3.push(v3);
    curve4.push(v4);

    /* Live label text */
    char b[20];
    snprintf(b, sizeof(b), "C1: %4u", (unsigned)v1); dwin.writeString(VP_LABEL_TEXT_1, b);
    snprintf(b, sizeof(b), "C2: %4u", (unsigned)v2); dwin.writeString(VP_LABEL_TEXT_2, b);
    snprintf(b, sizeof(b), "C3: %4u", (unsigned)v3); dwin.writeString(VP_LABEL_TEXT_3, b);
    snprintf(b, sizeof(b), "C4: %4u", (unsigned)v4); dwin.writeString(VP_LABEL_TEXT_4, b);

    /* Color cues based on value band */
    dwin.setTextColor(VP_LABEL_COLOR_1, bandColor(v1));
    dwin.setTextColor(VP_LABEL_COLOR_2, bandColor(v2));
    dwin.setTextColor(VP_LABEL_COLOR_3, bandColor(v3));
    dwin.setTextColor(VP_LABEL_COLOR_4, bandColor(v4));
  }
}