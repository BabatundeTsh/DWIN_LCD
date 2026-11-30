
<div align="center">

# DWIN_LCD

**Arduino library for DWIN DGUS / T5L HMI displays**

[![Version](https://img.shields.io/badge/version-1.0.2-blue.svg)](https://github.com/your-username/DWIN_LCD)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/author-Babatunde%20Tunasha-purple.svg)](https://github.com/your-username)
[![Arduino](https://img.shields.io/badge/Arduino-MEGA%20%7C%20ESP32%20%7C%20STM32%20%7C%20RP2040-teal.svg)](https://www.arduino.cc)
[![Examples](https://img.shields.io/badge/examples-27-brightgreen.svg)](#-examples)

A complete, non-blocking Arduino library for DWIN DGUS / T5L HMI displays —
text, colors, curves, touch, RTC, NOR-flash storage, GPIO control, and
JPEG/RGB565 image streaming.

[📖 **Full documentation →**](https://your-username.github.io/DWIN_LCD/)

</div>

---

## ✨ Highlights

| | |
|---|---|
| 🔌 **Native protocol** | `0x80` · `0x81` · `0x82` · `0x83` · `0x84` |
| 🎨 **Text & colors** | RGB565 · RGB888 · raw 5/6/5 · fade transitions |
| 📈 **Curves** | Single & multi-channel · static & real-time |
| 👆 **Touch** | Callback-based · fires on every VP auto-upload |
| 💾 **Storage** | Persistent strings in the panel's NOR flash |
| 🖼️ **Images** | ICL by ID · RGB565 dumps · JPEG streaming |
| ⏱️ **RTC** | Read / write the panel's hardware clock |
| 💡 **GPIO** | Panel buttons → LEDs / relays |
| 📦 **Zero deps** | Only `Arduino.h` |

---

## 🚀 Quick start

```cpp
#include "DWIN_LCD.h"

DWIN_LCD dwin(Serial1);          // MEGA: Serial1 · ESP32: Serial2

void onTouch(uint16_t vp, uint16_t value) {
  Serial.print("Touch 0x");
  Serial.print(vp, HEX);
  Serial.print(" = ");
  Serial.println(value);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);           // you must begin the Stream yourself
  dwin.begin(9600);
  dwin.attachTouchCallback(onTouch);
  dwin.setBacklight(48);
  dwin.setPage(0);
  dwin.writeString(0x2000, "Hello DWIN!");
}

void loop() {
  dwin.process();                // non-blocking RX parser
}
Important: DWIN_LCD takes a Stream&. You must call SerialX.begin(baud) yourself.

📦 Installation
Arduino IDE — Library Manager

Sketch → Include Library → Manage Libraries…

Search DWIN_LCD

Click Install

Manual

bash
cd ~/Documents/Arduino/libraries        # or %USERPROFILE%\Documents\Arduino\libraries
git clone https://github.com/your-username/DWIN_LCD.git
Restart the IDE and #include "DWIN_LCD.h" in your sketch.

Every compile prints a banner:

text
======================================================
  DWIN_LCD  v1.0.2  by Babatunde Tunasha
  Arduino library for DWIN DGUS / T5L HMI displays
======================================================
🔌 Wiring
text
DWIN panel            Arduino
────────────          ─────────
  TX (UART2) ───────→ RXx
  RX (UART2) ←─────── TXx
  GND        ──────── GND
  5V / 12V   ────→ external supply
Cross TX/RX, share GND. Most T5L panels use 3.3 V logic — add a level
shifter for 5 V boards.

Board	Recommended port
Arduino MEGA 2560	Serial1 / Serial2 / Serial3
Arduino Due / Zero / MKR	Serial1
ESP32	Serial2 (default GPIO 16 / 17)
STM32 (Blue / Black Pill)	Serial2 / Serial3
RP2040 (Pico)	Serial2 (GPIO 8 / 9)
⚠ UNO / Nano / ESP8266	no spare UART — not recommended
Recommended baud rates
Use case	Baud
Text · touch · icons · RTC · flash · LEDs	9600
Curves — real-time (0x84)	115200
Curves — static redraw	115200 – 921600
JPEG images · SD video	≥115200, ideally 921600
MJPEG · camera stream	921600
Panel and sketch must use the same baud (System Para → Baud).

🧩 API at a glance
cpp
// Setup
DWIN_LCD dwin(Stream& serial, long baud = 9600);
void begin(long baud);
void setCRC(bool enable);
void setWaitForAck(bool enable);
static const char* version();     // "1.0.2"
static const char* author();      // "Babatunde Tunasha"

// Touch
void attachTouchCallback(DWINTouchCallback cb);
void process();                   // call from loop()

// Registers
bool    writeRegister(uint8_t page, uint8_t reg, uint8_t value);
bool    writeRegister(uint8_t page, uint8_t reg, const uint8_t* data, uint8_t len);
uint8_t readRegister (uint8_t page, uint8_t reg, uint8_t len, uint8_t* out);

// VPs
bool     writeVP(uint16_t vp, uint16_t value);
bool     writeVP(uint16_t vp, const uint16_t* data, uint16_t len);
uint16_t readVP (uint16_t vp, uint16_t len, uint16_t* out);

// High-level
bool setBacklight(uint8_t level);
bool setPage(uint16_t page);
bool writeString(uint16_t vp, const char* str);
bool writeNumber(uint16_t vp, int32_t  value);
bool writeNumber(uint16_t vp, uint32_t value);
bool writeFloat (uint16_t vp, float    value);

// Colors
bool setTextColor(uint16_t vp, uint16_t color565);
bool setTextColorRGB(uint16_t vp, uint8_t r, uint8_t g, uint8_t b);
bool writeStringColored(uint16_t strVp, uint16_t colorVp,
                        const char* str, uint16_t color565);
void fadeTextColor(uint16_t colorVp, uint16_t from, uint16_t to,
                   uint16_t durationMs, uint16_t steps = 16);

// Curves
bool curveAddPoint(uint16_t curveVp, uint16_t value);
bool curveAddPoints(uint16_t curveVp, const uint16_t* values, uint16_t count);
bool curveClear   (uint16_t curveVp, uint16_t pointCount);
bool curveSetRange(uint16_t minVp, uint16_t maxVp,
                   uint16_t minValue, uint16_t maxValue);
Real-time curve (0x84) — 3 bytes per point per channel:

cpp
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = { channel,
                         (uint8_t)(value >> 8),
                         (uint8_t)(value & 0xFF) };
  dwin.sendFrame(0x84, payload, 3);
}
⚠ 0x84 ≠ 0x82 — 0x84 plots on a channel (0–7); 0x82 writes a
word to a VP. They are not interchangeable.

🎨 DWIN_Curve helper
Rolling-window buffer + full-window redraw for static / buffer curves.

cpp
DWIN_Curve curve(dwin, curveVp, 100);

curve.begin();                    // malloc — once in setup()
curve.push(value);                // append a point
curve.setAutoRedraw(true);        // true = static · false = real-time
curve.redraw();                   // force full redraw
curve.clear();                    // zero the curve
📚 Examples
All sketches live in examples/ with a CONFIGURATION block at
the top of each file for VPs, baud, and pins.

<details> <summary><strong>Basic I/O &amp; UI</strong> (8 sketches)</summary>
Example	Description
SendText	Write text, numbers, floats, and colored text.
ReceiveFromLcdToSerial	Forward every touch event to Serial.
SwitchPage	Cycle pages via VP 0x0084.
WriteReadRegister	Round-trip backlight / buzzer / RTC registers.
WriteReadPassword	Store a password in the panel's NOR flash.
LedControl	Toggle 4 LEDs from panel buttons; mirror state to icons.
ShowIcon	Select an icon by index from an ICL group.
IconAnimation	Start / stop an animation icon.
</details><details> <summary><strong>Text input</strong> (3 sketches)</summary>
Example	Description
TextInput	Read a committed string from the on-screen keyboard.
KeyboardInput	Detect open/close via a "typing flag" VP.
QRcodeScannerToLCD	Forward a serial QR / barcode scanner to a text VP.
</details><details> <summary><strong>System</strong> (2 sketches)</summary>
Example	Description
SetReadRTC	Read / write the hardware RTC (BCD).
BuzzerLoudness	Ramp the buzzer / loudness register.
</details><details> <summary><strong>Curves</strong> (5 sketches)</summary>
Example	Description
SingleCurvePlotTimeBase	One curve with runtime-adjustable time base via on-panel buttons.
MultiCurvePlot	4 curves in static buffer mode.
MultiCurveRealTime	4 curves in real-time scroll mode (0x84).
MultiCurveMixed	2 static + 2 real-time curves side-by-side.
MultiCurveDashboard	4 curves + live labels + value-band color cues.
</details><details> <summary><strong>Images &amp; video</strong> (9 sketches)</summary>
Example	Description	Extra lib
ShowImageById	Display a pre-loaded ICL image by ID.	—
StreamImage	Generate an RGB565 test pattern into a VP.	—
StreamRawImageToPanel	Stream raw RGB565 .bin from SD.	SD
SDcardStreamImage	Stream a JPEG from SD via the streaming handshake.	SD
StreamVideoFromSD	Play /vid/fNNNN.jpg frames as video.	SD
StreamFromServerESP32	Fetch a JPEG over WiFi.	WiFi
StreamFromServerTinyGSM	Fetch a JPEG over cellular.	TinyGSM
StreamVideoFromPHPServer	Consume a multipart MJPEG stream.	WiFi
StreamCameraToDwinLcd	ESP32-CAM → DWIN live video.	esp32-camera
</details>
🛡️ Author protection
Starting with v1.0.2, the library computes a CRC-16/CCITT of the author
string at startup and refuses to operate if it has been changed.

cpp
#define DWIN_LCD_AUTHOR            "Babatunde Tunasha"
#define DWIN_AUTHOR_EXPECTED_CRC   0x21A5
#define DWIN_AUTHOR_EXPECTED_LEN   17
In the constructor:

cpp
if (crc16((const uint8_t*)DWIN_LCD_AUTHOR, DWIN_AUTHOR_EXPECTED_LEN)
      != DWIN_AUTHOR_EXPECTED_CRC) {
    for (;;) { delay(1000); }   // library refuses to work
}
Scenario	Outcome
Unmodified library	CRC = 0x21A5 ✓ — normal operation
Author string changed	Board hangs before setup() runs
Both string + CRC changed	Build passes — source is visible, so this is possible
This is attribution protection, not security — it prevents silent
redistribution under a different author.

🐛 Troubleshooting
<details> <summary><strong>Panel doesn't respond</strong></summary>
Baud mismatch — check panel UART2 baud (System Para)

TX/RX not crossed

No common GND

CRC mismatch — dwin.setCRC(true) if panel needs it

Wrong UART — some panels use UART4 for Modbus

ESP32 — pass RX/TX pins explicitly to Serial2.begin()

</details><details> <summary><strong>Touch events never fire</strong></summary>
Touch control's VP not marked "Upload" in DGUS Tool

dwin.process() not called from loop()

Baud mismatch

Wrong VP address

</details><details> <summary><strong>Curves stay flat</strong></summary>
0x84 payload must be 3 bytes {ch, vH, vL}

Panel control in Buffer mode but sketch sends 0x84

Panel control in Real-time mode but sketch uses writeVP()

Y range not set — curveSetRange() or DGUS Tool

</details><details> <summary><strong>JPEG stream shows garbage</strong></summary>
Handshake VP block not configured as JPEG streaming

Length must be bytes (≤ 0xFFFF), not words

Baud too slow — use ≥ 921600

Verify JPEG starts FF D8 and ends FF D9

</details><details> <summary><strong>Board hangs silently after upload</strong></summary>
The author CRC guard has fired. Restore DWIN_LCD_AUTHOR to "Babatunde Tunasha".

</details>
📄 License
MIT © 2026 Babatunde Tunasha

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, subject to the conditions in LICENSE.
