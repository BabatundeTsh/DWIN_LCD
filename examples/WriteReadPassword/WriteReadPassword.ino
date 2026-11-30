/*
  ===================================================
  Author - Babatunde Tunasha
  ===================================================

  File: WriteReadPassword.ino

  WriteReadPassword - store a password string in the DWIN panel's
  on‑chip NOR flash and read it back.

  The panel reserves VP 0x0008 as the NOR_FLASH_RW_CMD interface.
  It accepts a 4‑word (8‑byte) command:

    Word 0 (D7)   : Mode   – 0x5A = read, 0xA5 = write
    Word 1 (D6:4) : Flash address (18‑bit, even)  – 0x000000..0x03FFFE
    Word 2 (D3:2) : Variable‑space address (even)
    Word 3 (D1:0) : Length in words (even)

  Workflow:
    1. Pack the password string into a variable VP (RAM).
    2. Write the 4‑word command to VP 0x0008 with mode = 0xA5 (write).
    3. Poll VP 0x0008 until its high byte clears (operation complete).
    4. Issue the read command (mode = 0x5A) to copy flash → variable VP.
    5. Read the string back with readVP().

  Panel setup (DGUS Tool):
    * Nothing to configure – VP 0x0008 is a built‑in system interface.

  Note:
    * Flash writes survive power cycles; RAM does not.
    * Use only even addresses and even lengths.
    * Do not write to the flash area reserved for the OS / GUI.
    * The demo uses a small password ("DWIN2026") stored at flash
      address 0x000100 (word address).
*/

#include <DWIN_LCD.h>

/* ============================ CONFIGURATION =========================== */
#define DWIN_SERIAL         Serial1
#define DWIN_BAUD           9600

/* Variable‑space scratch areas (RAM) */
#define VP_PASSWORD_RAM     0x2000          /* working copy before write */
#define VP_PASSWORD_READ    0x2100          /* copy after flash read     */

/* Flash location (word address) – must be even */
#define FLASH_ADDR          0x0100          /* 0x0100..0x0100+len-1      */

/* Password to store */
static const char PASSWORD[] = "DWIN2026";
#define PASSWORD_WORDS      ((sizeof(PASSWORD) + 1) / 2)   /* incl. NUL  */

/* Polling limits for flash operation completion */
#define FLASH_TIMEOUT_MS    500
#define FLASH_POLL_MS       10
/* ====================================================================== */

DWIN_LCD dwin(DWIN_SERIAL);

/* ---------- NOR flash command builder ---------- */
static void buildFlashCmd(uint16_t cmd[4],
                          uint8_t  mode,
                          uint32_t flashAddr,
                          uint16_t varAddr,
                          uint16_t wordLen) {
  cmd[0] = (uint16_t)mode;
  cmd[1] = (uint16_t)((flashAddr >> 16) & 0x03);   /* high 2 bits (D6:4) */
  cmd[2] = (uint16_t)(flashAddr & 0xFFFF);         /* low 16 bits        */
  cmd[3] = (uint16_t)((varAddr << 0) | (wordLen << 0)); /* placeholder    */
  /* The DWIN spec packs varAddr and length into separate words:        */
  /*   Word 2 (D3:2) = varAddr                                          */
  /*   Word 3 (D1:0) = wordLen                                          */
  /* Re‑build correctly:                                                 */
  cmd[2] = varAddr;
  cmd[3] = wordLen;
}

/* ---------- Wait for flash operation to finish ---------- */
static bool waitFlashDone(uint32_t timeoutMs = FLASH_TIMEOUT_MS) {
  uint32_t start = millis();
  while (millis() - start < timeoutMs) {
    uint16_t status = 0;
    if (dwin.readVP(0x0008, 1, &status) != 1) return false;
    /* High byte of VP 0x0008 clears to 0x00 when done */
    if ((status & 0xFF00) == 0x0000) return true;
    delay(FLASH_POLL_MS);
  }
  return false;   /* timeout */
}

/* ---------- Pack a string into words (2 chars per word) ---------- */
static uint16_t packString(const char *s, uint16_t *out, uint16_t maxWords) {
  uint16_t len   = (uint16_t)strlen(s);
  uint16_t words = (uint16_t)((len + 1 + 1) / 2);   /* include NUL, round up */
  if (words > maxWords) words = maxWords;

  memset(out, 0, words * sizeof(uint16_t));
  for (uint16_t i = 0; i < len && i < words * 2; i++) {
    if (i & 1) out[i / 2] |= ((uint16_t)(uint8_t)s[i] << 8);
    else       out[i / 2]  = (uint16_t)(uint8_t)s[i];
  }
  return words;
}

/* ---------- Unpack words back into a string ---------- */
static void unpackString(const uint16_t *in, uint16_t words, char *out) {
  uint16_t k = 0;
  for (uint16_t i = 0; i < words; i++) {
    uint8_t lo = (uint8_t)(in[i] & 0xFF);
    uint8_t hi = (uint8_t)((in[i] >> 8) & 0xFF);
    if (lo) out[k++] = (char)lo;
    if (hi) out[k++] = (char)hi;
  }
  out[k] = '\0';
}

/* ---------- High‑level: write a string to flash ---------- */
static bool flashWriteString(uint32_t flashAddr,
                             uint16_t varAddr,
                             const char *s) {
  uint16_t words[16];
  uint16_t wc = packString(s, words, 16);

  /* 1. Copy the string into variable space */
  if (!dwin.writeVP(varAddr, words, wc)) return false;

  /* 2. Issue NOR flash write command */
  uint16_t cmd[4];
  buildFlashCmd(cmd, 0xA5, flashAddr, varAddr, wc);
  if (!dwin.writeVP(0x0008, cmd, 4)) return false;

  /* 3. Wait for the panel to finish */
  return waitFlashDone();
}

/* ---------- High‑level: read a string from flash ---------- */
static bool flashReadString(uint32_t flashAddr,
                            uint16_t varAddr,
                            uint16_t wordLen,
                            char *out) {
  /* 1. Issue NOR flash read command (copies flash → RAM) */
  uint16_t cmd[4];
  buildFlashCmd(cmd, 0x5A, flashAddr, varAddr, wordLen);
  if (!dwin.writeVP(0x0008, cmd, 4)) return false;

  /* 2. Wait for the panel to finish */
  if (!waitFlashDone()) return false;

  /* 3. Read the string from variable space */
  uint16_t buf[16];
  uint16_t n = dwin.readVP(varAddr, wordLen, buf);
  if (n == 0) return false;
  unpackString(buf, n, out);
  return true;
}

void setup() {
  Serial.begin(115200);
  DWIN_SERIAL.begin(DWIN_BAUD);
  dwin.begin(DWIN_BAUD);
  dwin.setCRC(false);          /* set true only if your panel needs CRC */
  dwin.setPage(0);

  Serial.println();
  Serial.println("=== WriteReadPassword demo ===");
  Serial.print("Password to store: \"");
  Serial.print(PASSWORD);
  Serial.println("\"");

  /* ---- 1. Write password to NOR flash ---- */
  Serial.println("Writing password to flash...");
  bool okWrite = flashWriteString(FLASH_ADDR, VP_PASSWORD_RAM, PASSWORD);
  Serial.print("Flash write: ");
  Serial.println(okWrite ? "PASS" : "FAIL");

  /* ---- 2. Read password back from NOR flash ---- */
  Serial.println("Reading password from flash...");
  char readBack[32] = {0};
  bool okRead = flashReadString(FLASH_ADDR,
                                VP_PASSWORD_READ,
                                PASSWORD_WORDS,
                                readBack);
  Serial.print("Flash read:  ");
  Serial.println(okRead ? "PASS" : "FAIL");
  if (okRead) {
    Serial.print("Read back:    \"");
    Serial.print(readBack);
    Serial.println("\"");
  }

  /* ---- 3. Verify ---- */
  if (okWrite && okRead) {
    bool match = (strcmp(PASSWORD, readBack) == 0);
    Serial.print("Password match: ");
    Serial.println(match ? "YES" : "NO");
  }

  Serial.println("=== Demo complete ===");
  Serial.println("(The password remains stored in flash after power‑off.)");
}

void loop() {
  dwin.process();

  /* Optional: re‑verify the stored password every 30 seconds */
  static uint32_t last = 0;
  if (millis() - last > 30000) {
    last = millis();

    char verify[32] = {0};
    if (flashReadString(FLASH_ADDR, VP_PASSWORD_READ,
                        PASSWORD_WORDS, verify)) {
      Serial.print("Heartbeat – stored password: \"");
      Serial.print(verify);
      Serial.println("\"");
    } else {
      Serial.println("Heartbeat – flash read FAILED");
    }
  }
}