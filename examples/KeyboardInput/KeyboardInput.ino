/*

  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  KeyboardInput - detect when the keyboard opens/closes using a "typing
  flag" VP and commit the result when the keyboard closes.
*/
#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL     Serial1
#define DWIN_BAUD       9600
#define VP_INPUT        0x2000
#define VP_RESULT       0x2010
#define VP_TYPING_FLAG  0x1000    /* 1 while keyboard is open */
#define MAX_INPUT_WORDS 20
#define POLL_MS         100
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

static bool  lastTyping = false;
static uint32_t lastPoll = 0;

void commitInput() {
  uint16_t raw[MAX_INPUT_WORDS];
  uint16_t n = dwin.readVP(VP_INPUT, MAX_INPUT_WORDS, raw);

  char out[MAX_INPUT_WORDS * 2 + 1];
  uint8_t k = 0;
  for (uint16_t i = 0; i < n && k < sizeof(out) - 1; i++) {
    uint8_t lo = raw[i] & 0xFF;
    uint8_t hi = (raw[i] >> 8) & 0xFF;
    if (lo) out[k++] = (char)lo;
    if (hi) out[k++] = (char)hi;
  }
  out[k] = '\0';

  if (k > 0) {
    Serial.print("Keyboard commit: "); Serial.println(out);
    dwin.writeString(VP_RESULT, out);
  }
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  dwin.writeString(VP_INPUT, "");
}

void loop() {
  dwin.process();
  if (millis() - lastPoll < POLL_MS) return;
  lastPoll = millis();

  uint16_t flag = 0;
  if (dwin.readVP(VP_TYPING_FLAG, 1, &flag) != 1) return;

  bool typingNow = (flag != 0);
  if (lastTyping && !typingNow) commitInput();
  lastTyping = typingNow;
}