/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  QRcodeScannerToLCD - read a serial QR/barcode scanner (GM65, etc.) and
  write the decoded string to the DWIN text VP.
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL       Serial1
#define DWIN_BAUD         9600
#define SCANNER_SERIAL    Serial2
#define SCANNER_BAUD      9600
#define VP_QR_RESULT      0x2000
#define VP_QR_COLOR       0x3000
#define MAX_QR_LEN        128
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  SCANNER_SERIAL.begin(SCANNER_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setPage(0);
  dwin.writeString(VP_QR_RESULT, "Scan a QR code...");
  Serial.println("Waiting for scanner...");
}

void loop() {
  dwin.process();

  static char    buf[MAX_QR_LEN];
  static uint8_t idx = 0;

  while (SCANNER_SERIAL.available()) {
    char c = (char)SCANNER_SERIAL.read();
    if (c == '\r' || c == '\n') {
      if (idx > 0) {
        buf[idx] = '\0';
        dwin.writeString(VP_QR_RESULT, buf);
        dwin.writeStringColored(VP_QR_RESULT, VP_QR_COLOR, buf, DWIN_GREEN);
        Serial.print("QR: "); Serial.println(buf);
        idx = 0;
      }
    } else if (idx < MAX_QR_LEN - 1) {
      buf[idx++] = c;
    }
  }
}