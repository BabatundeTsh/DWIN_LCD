/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  TextInput - read a string typed on the DWIN on-screen keyboard.

  Panel setup (DGUS Tool):
    * Place a "Text Input" control bound to VP_INPUT.
    * Set its word length >= MAX_INPUT_WORDS (e.g. 20 words = 40 chars).
    * Place a "Text Display" control bound to VP_RESULT for confirmation.
    * A touch on VP_INPUT triggers onTouch() once the entry is committed.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           9600
#define VP_INPUT            0x2000          /* text input VP (20 words) */
#define VP_RESULT           0x2010          /* echo-back text display  */
#define MAX_INPUT_WORDS     20
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);
volatile bool inputReady = false;

/* ---------- Touch callback: fires when entry is committed ---------- */
void onTouch(uint16_t vp, uint16_t value) {
  if (vp == VP_INPUT) inputReady = true;
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.attachTouchCallback(onTouch);
  dwin.setPage(0);

  dwin.writeString(VP_INPUT,  "");          /* clear field             */
  dwin.writeString(VP_RESULT, "Waiting...");/* placeholder in echo VP  */

  Serial.println("TextInput ready - tap the input field on the panel");
}

void loop() {
  dwin.process();

  if (!inputReady) return;
  inputReady = false;

  /* Read the whole VP block */
  uint16_t raw[MAX_INPUT_WORDS];
  uint16_t n = dwin.readVP(VP_INPUT, MAX_INPUT_WORDS, raw);

  /* Decode ASCII packed 2 chars per word (lo byte first, then hi byte) */
  char out[MAX_INPUT_WORDS * 2 + 1];
  uint8_t k = 0;
  for (uint16_t i = 0; i < n && k < sizeof(out) - 1; i++) {
    uint8_t lo = (uint8_t)(raw[i] & 0xFF);
    uint8_t hi = (uint8_t)((raw[i] >> 8) & 0xFF);
    if (lo) out[k++] = (char)lo;
    if (hi) out[k++] = (char)hi;
  }
  out[k] = '\0';

  Serial.print("Input: \"");
  Serial.print(out);
  Serial.println("\"");

  /* Echo back to a text display control */
  dwin.writeString(VP_RESULT, out);
}