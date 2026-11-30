/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  File: LedControl.ino

  LedControl - turn 4 LEDs on/off from DWIN panel buttons.

  Panel setup (DGUS Tool):
    Touch Button 1 -> VP_BTN_1  (mark "Upload")
    Touch Button 2 -> VP_BTN_2  (mark "Upload")
    Touch Button 3 -> VP_BTN_3  (mark "Upload")
    Touch Button 4 -> VP_BTN_4  (mark "Upload")

  Each tap toggles the matching LED and updates a panel icon
  (0 = off, 1 = on).
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL   Serial1
#define DWIN_BAUD     9600

/* LED pins */
#define LED_1         2
#define LED_2         3
#define LED_3         4
#define LED_4         5

/* Panel VP addresses */
#define VP_BTN_1      0x1000     /* touch button 1 */
#define VP_BTN_2      0x1001     /* touch button 2 */
#define VP_BTN_3      0x1002     /* touch button 3 */
#define VP_BTN_4      0x1003     /* touch button 4 */

#define VP_ICON_1     0x1100     /* icon 1 (0 = off, 1 = on) */
#define VP_ICON_2     0x1101
#define VP_ICON_3     0x1102
#define VP_ICON_4     0x1103
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

/* LED state: false = off, true = on */
bool led1 = false;
bool led2 = false;
bool led3 = false;
bool led4 = false;

/* ---------- Touch callback ---------- */
void onTouch(uint16_t vp, uint16_t value) {

  if (vp == VP_BTN_1) {
    led1 = !led1;
    digitalWrite(LED_1, led1 ? HIGH : LOW);
    dwin.writeVP(VP_ICON_1, led1 ? 1 : 0);
  }

  else if (vp == VP_BTN_2) {
    led2 = !led2;
    digitalWrite(LED_2, led2 ? HIGH : LOW);
    dwin.writeVP(VP_ICON_2, led2 ? 1 : 0);
  }

  else if (vp == VP_BTN_3) {
    led3 = !led3;
    digitalWrite(LED_3, led3 ? HIGH : LOW);
    dwin.writeVP(VP_ICON_3, led3 ? 1 : 0);
  }

  else if (vp == VP_BTN_4) {
    led4 = !led4;
    digitalWrite(LED_4, led4 ? HIGH : LOW);
    dwin.writeVP(VP_ICON_4, led4 ? 1 : 0);
  }
}

void setup() {
  Serial.begin(115200);

  /* LED pins as outputs, all off */
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);
  pinMode(LED_4, OUTPUT);
  digitalWrite(LED_1, LOW);
  digitalWrite(LED_2, LOW);
  digitalWrite(LED_3, LOW);
  digitalWrite(LED_4, LOW);

  /* DWIN */
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.attachTouchCallback(onTouch);
  dwin.setPage(0);

  /* Start with all icons showing "off" */
  dwin.writeVP(VP_ICON_1, 0);
  dwin.writeVP(VP_ICON_2, 0);
  dwin.writeVP(VP_ICON_3, 0);
  dwin.writeVP(VP_ICON_4, 0);
}

void loop() {
  dwin.process();
}