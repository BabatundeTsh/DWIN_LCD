/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  File: SingleCurvePlotTimeBase.ino
  (renamed from SingleCurvePlot.ino)

  SingleCurvePlotTimeBase - plot a single curve with a runtime-adjustable
  TIME BASE.

  Two modes (selected by CURVE_MODE):
    A) STATIC / buffer mode   -> DWIN_Curve with autoRedraw=true
    B) REAL-TIME scroll mode  -> command 0x84 to the curve CHANNEL

  Time base = the number of milliseconds between samples.
  Larger time base  -> slower sampling -> wider time window shown
  Smaller time base -> faster sampling -> narrower time window shown

  Change at runtime with two touch buttons:
    VP_BTN_TB_UP   -> next-slower step (window widens)
    VP_BTN_TB_DOWN -> next-faster step (window narrows)
  Current time base and resulting window span are shown on VP_TB_TEXT.

  Panel setup (DGUS Tool):
    * Curve control: bind to VP_CURVE_DATA (static) or CURVE_CHANNEL (real-time)
    * Text Display:  bind to VP_TB_TEXT   (>= 20 words, ASCII)
    * Two Touch Buttons: bind their VP pointers to VP_BTN_TB_UP / VP_BTN_TB_DOWN
      and set them to "Upload" so the library receives the touch event.

  Practical minimum sample intervals:
    * Real-time mode: ~1 ms at 115200 (only ~7 bytes per point)
    * Static mode:   ~25 ms at 115200 (200-byte redraw + ACK)
                     ~5 ms  at 921600
  If you request a sample interval the panel cannot sustain, the loop
  naturally self-throttles to the achievable rate (it just runs slower
  than the requested time base). Raise DWIN_BAUD if you need more speed.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           115200
#define CURVE_MODE          1               /* 0 = static, 1 = real-time */

#define VP_CURVE_DATA       0x4000          /* static mode: data VP block */
#define CURVE_CHANNEL       0               /* real-time mode: channel 0..7 */

#define VP_TB_TEXT          0x2100          /* text display: current TB    */
#define VP_BTN_TB_UP        0x1000          /* touch: slower               */
#define VP_BTN_TB_DOWN      0x1001          /* touch: faster               */

#define CURVE_POINTS        100
#define TIME_BASE_DEFAULT   4               /* index into ladder           */
/* ====================================================================== */

/*
  Time-base ladder in milliseconds per sample.
  index 0 = fastest (narrowest window)
  last   = slowest (widest window)
  With CURVE_POINTS = 100:
     5 ms -> 0.5 s window
    50 ms -> 5   s window
  1000 ms -> 100 s window
*/
static const uint16_t TIME_BASE_MS[] = {
  5, 10, 20, 50, 100, 200, 500, 1000
};
static const uint8_t  TIME_BASE_COUNT =
    (uint8_t)(sizeof(TIME_BASE_MS) / sizeof(TIME_BASE_MS[0]));

DWIN_LCD   dwin(DWIN_SERIAL);
DWIN_Curve curve(dwin, VP_CURVE_DATA, CURVE_POINTS);

/* ---------- Runtime state ---------- */
static uint8_t         g_tbIndex   = TIME_BASE_DEFAULT;
static uint16_t        g_sampleMs  = TIME_BASE_MS[TIME_BASE_DEFAULT];
static volatile bool   g_tbDirty   = true;      /* trigger display refresh */

/* ---------- Real-time 0x84 sender (CORRECTED) ---------- */
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = {
    channel,
    (uint8_t)(value >> 8),
    (uint8_t)(value & 0xFF)
  };
  dwin.sendFrame(0x84, payload, 3);
}

/* ---------- Time-base display ---------- */
static void updateTimeBaseDisplay() {
  float windowSec = (CURVE_POINTS * (float)g_sampleMs) / 1000.0f;
  char  buf[40];

  if (windowSec < 1.0f) {
    /* Sub-second window: show in ms for clarity */
    snprintf(buf, sizeof(buf), "TB:%ums  Win:%ums",
             (unsigned)g_sampleMs, (unsigned)(windowSec * 1000.0f));
  } else {
    snprintf(buf, sizeof(buf), "TB:%ums  Win:%.1fs",
             (unsigned)g_sampleMs, windowSec);
  }
  dwin.writeString(VP_TB_TEXT, buf);
}

/* ---------- Touch callback: adjust time base ---------- */
void onTouch(uint16_t vp, uint16_t value) {
  if (value == 0) return;                     /* ignore release edge */

  if (vp == VP_BTN_TB_UP && (g_tbIndex + 1) < TIME_BASE_COUNT) {
    g_tbIndex++;
    g_sampleMs = TIME_BASE_MS[g_tbIndex];
    g_tbDirty  = true;
  } else if (vp == VP_BTN_TB_DOWN && g_tbIndex > 0) {
    g_tbIndex--;
    g_sampleMs = TIME_BASE_MS[g_tbIndex];
    g_tbDirty  = true;
  }
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.attachTouchCallback(onTouch);
  dwin.setPage(0);

  curve.begin();
  curve.setAutoRedraw(CURVE_MODE == 0);

  /* Initialise time base and label */
  g_sampleMs = TIME_BASE_MS[g_tbIndex];
  updateTimeBaseDisplay();
  g_tbDirty = false;

  Serial.print("SingleCurvePlotTimeBase ready  TB = ");
  Serial.print(g_sampleMs);
  Serial.println(" ms");
}

void loop() {
  dwin.process();

  /* Refresh label when the time base changes */
  if (g_tbDirty) {
    g_tbDirty = false;
    updateTimeBaseDisplay();
    Serial.print("TB -> ");
    Serial.print(g_sampleMs);
    Serial.println(" ms");
  }

  /* Sample at the current time base */
  static uint32_t last = 0;
  if (millis() - last >= g_sampleMs) {
    last = millis();
    uint16_t v = (uint16_t)(512 + 400 * sinf(millis() * 0.002f));

    if (CURVE_MODE == 0) curve.push(v);
    else                 plotRealTime(CURVE_CHANNEL, v);
  }
}