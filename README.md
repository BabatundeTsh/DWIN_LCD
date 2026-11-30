
<div align="center">

# DWIN_LCD

**Arduino library for DWIN DGUS / T5L HMI displays**

[![Version](https://img.shields.io/badge/version-1.0.2-blue.svg)](https://github.com/your-username/DWIN_LCD)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/author-Babatunde%20Tunasha-purple.svg)](https://github.com/your-username)
[![Arduino](https://img.shields.io/badge/Arduino-MEGA%20%7C%20ESP32%20%7C%20STM32%20%7C%20RP2040-teal.svg)](https://www.arduino.cc)
[![Examples](https://img.shields.io/badge/examples-27-brightgreen.svg)](#-examples)

# DWIN_LCD

**A complete Arduino library for DWIN DGUS / T5L HMI displays.**

`DWIN_LCD` implements the full native DWIN serial protocol with a clean,
non-blocking API. It provides text, colors, curves, touch events, RTC,
NOR-flash storage, GPIO control, and JPEG/RGB565 image streaming — plus
**27 ready-to-run example sketches** covering every common HMI scenario.

| | |
|---|---|
| **Version** | 1.0.2 |
| **Author** | Babatunde Tsh |
| **License** | MIT |
| **Boards** | MEGA · ESP32 · ESP8266 · STM32 · RP2040 (any board with a spare hardware UART) |
| **Panels** | DWIN DMG · T5L (DGUS II) · DT (DGUS I) |

> **Author protection.** The library computes a CRC-16/CCITT of the author
> string at startup and refuses to operate if it has been changed. Expected
> CRC = **`0x21A5`** for `"Babatunde Tsh"`. See [§11](#11-author-protection).

---

## Contents

1. [Overview](#1-overview)
2. [Features](#2-features)
3. [Supported hardware](#3-supported-hardware)
4. [Installation](#4-installation)
5. [Wiring](#5-wiring)
6. [Quick start](#6-quick-start)
7. [API reference](#7-api-reference)
8. [DWIN_Curve helper](#8-dwin_curve-helper)
9. [Protocol reference](#9-protocol-reference)
10. [Examples](#10-examples)
11. [Author protection](#11-author-protection)
12. [PHP server files](#12-php-server-files)
13. [Troubleshooting](#13-troubleshooting)
14. [License](#14-license)

---

## 1. Overview

DWIN panels are smart displays that talk to a host MCU over UART using
a compact binary protocol (`0x80`–`0x84`). The panel owns the graphics
(fonts, icons, curve controls, JPEG decoders) and the MCU only sends
**variable-pointer writes** — a single 16-bit word can update a text
field, change a color, plot a curve point, or switch a page.

`DWIN_LCD` wraps that protocol behind a familiar Arduino API:

```cpp
dwin.writeString(0x2000, "Hello DWIN!");        // text
dwin.setTextColor(0x3000, DWIN_GREEN);          // color
dwin.writeVP(0x4000, 512);                      // number / curve
Every method is non-blocking by default — the RX parser and touch
callbacks cooperate with your loop() so the sketch stays responsive.

2. Features
Category	Capability
Protocol	Commands 0x80, 0x81, 0x82, 0x83, 0x84 (curve channel)
Framing	5A A5 <len> <cmd> <payload…> with optional CRC16-CCITT
I/O	Text, numbers, floats, RGB565 colors, fade transitions
Touch	Callback-based — fires on every auto-uploaded VP write
Curves	Single & multi-channel · static (buffer) & real-time (0x84)
Time base	Runtime-adjustable via on-panel buttons
Images	ICL image-by-ID · RGB565 VP dumps · JPEG streaming handshake
Storage	Persistent strings in the panel's on-chip NOR flash
GPIO	Panel buttons → LEDs / relays with PWM brightness
RTC	Read/write the panel's hardware clock
Dependencies	Only Arduino.h — no third-party libraries required
Portability	Works on any board with a spare HardwareSerial
3. Supported hardware
Panels
Family	Notes
T5L (DGUS II)	Full support — recommended
DMG series	Full support
DT series (DGUS I)	Full support; some controls use DGUS I layouts
Boards
Board	Spare UARTs	Recommended port
Arduino MEGA 2560	Serial1, Serial2, Serial3	Serial1 or Serial2
Arduino Due	Serial1, Serial2, Serial3	Serial1
Arduino Zero / MKR	Serial1 (one spare)	Serial1
ESP32	Serial1, Serial2 (custom pins)	Serial2 (default GPIO 16/17)
ESP8266	Serial1 (TX only)	⚠ see below
STM32 (Blue / Black Pill)	Serial1–Serial6	Serial2 or Serial3
RP2040 (Pico)	Serial1, Serial2	Serial2 (GPIO 8/9)
⚠ Arduino UNO / Nano / ESP8266 have no fully spare UART — the only
full-duplex port is shared with USB. They are not recommended for
this library. Use MEGA, ESP32, STM32, or RP2040.

Baud rates
Use case	Recommended baud
Text · touch · icons · RTC · flash · LEDs	9600
Curves — real-time (0x84)	115200
Curves — static redraw	115200 – 921600
JPEG images · SD video	≥115200, ideally 921600
MJPEG · camera stream	921600
Panel and sketch must use the same baud (System Para → Baud in DGUS Tool).

4. Installation
Arduino IDE — Library Manager
Sketch → Include Library → Manage Libraries…

Search DWIN_LCD

Click Install

Manual
bash
cd ~/Documents/Arduino/libraries      # macOS / Linux
# or %USERPROFILE%\Documents\Arduino\libraries on Windows
git clone https://github.com/your-username/DWIN_LCD.git
Restart the Arduino IDE, then include:

cpp
#include "DWIN_LCD.h"
Compile-time banner
Every compile prints the version banner once (from DWIN_LCD.cpp):

text
======================================================
  DWIN_LCD  v1.0.2  by Babatunde Tunasha
  Arduino library for DWIN DGUS / T5L HMI displays
======================================================
5. Wiring
Basic UART
text
DWIN panel            Arduino
────────────          ─────────
  TX (UART2) ───────→ RXx
  RX (UART2) ←─────── TXx
  GND        ──────── GND
  5V / 12V   ────→ external supply (per panel spec)
Cross TX / RX and share GND.

Most T5L panels use 3.3 V logic — add a level shifter for 5 V boards.

Example — MEGA
text
MEGA pin 19 (RX1)  ←──  DWIN TX (UART2)
MEGA pin 18 (TX1)  ──→  DWIN RX (UART2)
MEGA GND           ──── DWIN GND
Example — ESP32
cpp
#define DWIN_RX_PIN 16
#define DWIN_TX_PIN 17
Serial2.begin(9600, SERIAL_8N1, DWIN_RX_PIN, DWIN_TX_PIN);
text
ESP32 GPIO 16 (RX2) ←──  DWIN TX (UART2)
ESP32 GPIO 17 (TX2) ──→  DWIN RX (UART2)
ESP32 GND           ──── DWIN GND
6. Quick start
cpp
#include "DWIN_LCD.h"

DWIN_LCD dwin(Serial1);                // MEGA: Serial1; ESP32: Serial2

void onTouch(uint16_t vp, uint16_t value) {
  Serial.print("Touch 0x");
  Serial.print(vp, HEX);
  Serial.print(" = ");
  Serial.println(value);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);                 // you must begin the Stream yourself
  dwin.begin(9600);
  dwin.attachTouchCallback(onTouch);
  dwin.setBacklight(48);
  dwin.setPage(0);
  dwin.writeString(0x2000, "Hello DWIN!");
}

void loop() {
  dwin.process();                      // non-blocking RX parser
}
Important: the library takes a Stream&. You must call
SerialX.begin(baud) yourself — dwin.begin() only records the baud.

7. API reference
7.1 Constructor & setup
cpp
DWIN_LCD(Stream &serial, long baud = 9600);

void begin(long baud = 9600);
void setCRC(bool enable);              // default false
void setWaitForAck(bool enable);       // default true
void flushInput();

static const char* version();          // "1.0.2"
static const char* author();           // "Babatunde Tunasha"
7.2 Touch callbacks
cpp
typedef void (*DWINTouchCallback)(uint16_t vp, uint16_t value);

void attachTouchCallback(DWINTouchCallback cb);
void process();                        // call from loop()
inline void loop();                    // alias
process() drains the RX buffer and fires the callback once per
auto-uploaded 0x83 frame. The parser is persistent across calls, so
partial frames spanning multiple loop() iterations are handled
correctly.

Panel setup: every touch control must have its VP marked “Upload”
in DGUS Tool.

7.3 Register access
cpp
bool    writeRegister(uint8_t page, uint8_t reg,
                      const uint8_t *data, uint8_t len);
bool    writeRegister(uint8_t page, uint8_t reg, uint8_t value);
uint8_t readRegister(uint8_t page, uint8_t reg,
                     uint8_t len, uint8_t *out);
Common register	Page	Reg	Purpose
Backlight	0x00	0x01	0 = off, 1..64 = brightness
Buzzer / loudness	0x00	0x02	0 = off, 1..64 = duty
RTC read	0x00	0x10	7 BCD bytes YY MM DD HH MM SS WK
RTC write	0x00	0x9C	same layout
7.4 VP access
cpp
bool     writeVP(uint16_t vp, const uint16_t *data, uint16_t len);
bool     writeVP(uint16_t vp, uint16_t value);
uint16_t readVP (uint16_t vp, uint16_t len, uint16_t *out);
writeVP() chunks internally into frames of ≤120 words, so any length
up to 65535 words is safe. A single call may produce several DWIN frames
transparently.

7.5 High-level helpers
cpp
bool setBacklight(uint8_t level);
bool setPage(uint16_t page);                        // VP 0x0084
bool writeString(uint16_t vp, const char *str);     // ASCII, NUL-padded
bool writeNumber(uint16_t vp, int32_t  value);      // 32-bit signed, 2 words
bool writeNumber(uint16_t vp, uint32_t value);      // 32-bit unsigned, 2 words
bool writeFloat (uint16_t vp, float    value);      // IEEE-754, 2 words
7.6 Text colors
cpp
bool setTextColor   (uint16_t colorVp, uint16_t color565);
bool setTextColorRGB(uint16_t colorVp, uint8_t r, uint8_t g, uint8_t b);
bool setTextColor565(uint16_t colorVp, uint8_t r5, uint8_t g6, uint8_t b5);
bool writeStringColored(uint16_t strVp, uint16_t colorVp,
                        const char *str, uint16_t color565);
void fadeTextColor  (uint16_t colorVp, uint16_t from, uint16_t to,
                     uint16_t durationMs, uint16_t steps = 16);
Each Text Display control needs a color source VP assigned in DGUS
Tool. Write an RGB565 word to that VP to change the color at runtime.

7.7 Curves
cpp
bool curveAddPoint   (uint16_t curveVp, uint16_t value);
bool curveAddPoint8  (uint16_t curveVp, uint8_t  value);
bool curveAddPoints  (uint16_t curveVp, const uint16_t *values, uint16_t count);
bool curveAddPoints8 (uint16_t curveVp, const uint8_t  *values, uint16_t count);
bool curveClear      (uint16_t curveVp, uint16_t pointCount);
bool curveSetRange   (uint16_t minVp, uint16_t maxVp,
                      uint16_t minValue, uint16_t maxValue);
Real-time scroll (0x84) — send one 3-byte frame per point per channel:

cpp
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = {
    channel,
    (uint8_t)(value >> 8),
    (uint8_t)(value & 0xFF)
  };
  dwin.sendFrame(0x84, payload, 3);
}
⚠ 0x84 ≠ 0x82.
0x84 plots on a channel (0–7).
0x82 writes a word to a VP.
They are not interchangeable.

7.8 Color constants
Macro	RGB565
DWIN_BLACK	0x0000
DWIN_WHITE	0xFFFF
DWIN_RED	0xF800
DWIN_GREEN	0x07E0
DWIN_BLUE	0x001F
DWIN_YELLOW	0xFFE0
DWIN_CYAN	0x07FF
DWIN_MAGENTA	0xF81F
DWIN_ORANGE	0xFD20
DWIN_GRAY	0x8410
DWIN_LIGHTGRAY	0xC618
DWIN_DARKGRAY	0x4208
DWIN_BROWN	0xA145
DWIN_PINK	0xF81F
DWIN_PURPLE	0x781F
DWIN_LIME	0x07E0
DWIN_NAVY	0x000F
DWIN_TEAL	0x0410
DWIN_GOLD	0xFEA0
DWIN_SILVER	0xC618
Convert 8-bit RGB on the fly:

cpp
uint16_t c  = DWIN_RGB565(255, 128, 0);       // orange
uint16_t cr = DWIN_RGB565_RAW(31, 32, 0);     // same, raw 5/6/5
8. DWIN_Curve helper
Maintains a rolling window of samples on the Arduino side and
redraws the whole window to a data VP. Use this for static / buffer
curves.

cpp
DWIN_Curve curve(dwin, curveVp, maxPoints);

curve.begin();                     // malloc — call once in setup()
curve.push(value);                 // append a point
curve.setAutoRedraw(true|false);   // see table below
curve.redraw();                    // force full window redraw
curve.clear();                     // zero the curve

curve.count(); curve.point(i);
curve.minValue(); curve.maxValue();
Method	Behaviour
setAutoRedraw(true)	Full window redrawn on every push() — buffer mode
setAutoRedraw(false)	Only the new point is sent — real-time mode
The helper also tracks min/max so you can auto-scale the panel's Y-axis
via curveSetRange().

9. Protocol reference
9.1 Frame layout
text
┌────┬────┬──────┬─────┬────────────┬───────┐
│5Ah │A5h │ Byte │ Cmd │   Payload  │ CRC16 │
│    │    │Count │     │  (0..N)    │ opt.  │
└────┴────┴──────┴─────┴────────────┴───────┘
              │
              └── = 1 (cmd) + payload [+2 if CRC]
9.2 Commands
Cmd	Name	Payload	Response
0x80	Write register	page reg data…	"OK" / "NG"
0x81	Read register	page reg N	page reg N data…
0x82	Write VP	vpH vpL nH nL data…	"OK" / "NG"
0x83	Read VP	vpH vpL nH nL	vpH vpL nH nL data…
0x84	Write curve	channel vH vL	— (fire-and-forget)
9.3 Common VPs
VP	Purpose
0x0008	NOR flash read/write command (NOR_FLASH_RW_CMD)
0x0084 / 0x0085	Page / pre-loaded image switch (0x5A01, ID)
0x0016	Default touch report (if not using callback)
0x0080	System reset
0x00E0	Current page (read back)
9.4 Touch auto-upload
When a touch control's VP is marked “Upload”, the panel pushes:

text
5A A5 06 83 <VPH> <VPL> 02 <VALH> <VALL>
         ↑  ↑            ↑  ↑
        cmd VP           1-byte length  value
dispatchFrame() also accepts the standard read-response form
(5A A5 08 83 <VP> <N=00 02> <VAL>), so DGUS I and T5L variants both
work without configuration changes.

9.5 NOR flash interface (VP 0x0008)
Passed as a 4-word command:

text
Word 0 (D7)   : Mode – 0x5A = read, 0xA5 = write
Word 1 (D6:4) : Flash address (18-bit, even)
Word 2 (D3:2) : Variable-space address (even)
Word 3 (D1:0) : Length in words (even)
The operation is complete when the high byte of VP 0x0008 clears
to 0x00.

10. Examples
All sketches live in examples/ and share the same structure:

A CONFIGURATION block at the top holds every tunable constant (VPs,
baud, pins, timings).

A setup() initialises the panel and any hardware.

A loop() that calls dwin.process() every iteration.

10.1 Basic I/O & UI
SendText
Writes an ASCII string, a 32-bit integer, and a float to three separate
text VPs, and demonstrates colored text (writeStringColored). A rolling
millisecond counter updates the first VP every second.

Panel: three Text Display controls on 0x2000, 0x2010, 0x2020,
plus a color VP (0x3000) bound to the third control.

Learn: writeString, writeNumber, writeFloat,
writeStringColored.

ReceiveFromLcdToSerial
Forwards every touch event to the serial console.

Panel: any touch control with its VP marked “Upload”.

Learn: attachTouchCallback, process.

cpp
void onTouch(uint16_t vp, uint16_t value) {
  Serial.print("Touch 0x"); Serial.print(vp, HEX);
  Serial.print(" = "); Serial.println(value);
}
SwitchPage
Cycles through pages 0,1,2,3 every three seconds.

Panel: four pages, each with the same page-transition control.

Learn: setPage() → 5A A5 07 82 0084 5A01 <page>.

WriteReadRegister
Writes and reads back three system registers:

Backlight (page 0x00, reg 0x01)

Buzzer (page 0x00, reg 0x02)

RTC block — 7 bytes at reg 0x9C / 0x10

Prints PASS/FAIL for each round-trip.

Panel: nothing to configure — these registers are built into every
DGUS firmware.

Learn: writeRegister, readRegister, multi-byte writes, BCD
encoding, ACK parsing.

WriteReadPassword
Stores a password string in the panel's on-chip NOR flash and reads
it back after a simulated power cycle.

Panel: nothing — VP 0x0008 is a built-in interface.

Learn: NOR-flash 4-word command structure, status polling, packing
strings 2 chars per word.

Key snippet:

cpp
uint16_t cmd[4] = { 0xA5, 0x00, flashAddr & 0xFFFF, wordLen };
dwin.writeVP(0x0008, cmd, 4);
// poll VP 0x0008 until high byte == 0x00
LedControl
Toggles four physical LEDs from panel buttons and mirrors each LED's
state to an on-screen icon (frame 0 = off, frame 1 = on).

Panel: four Touch Buttons (0x1000..0x1003, Upload enabled) and
four Icon controls (0x1100..0x1103, 2-frame ICL group).

Wiring: each LED through a 220 Ω resistor on pins 2, 3, 4, 5.

Learn: the touch-callback → GPIO → VP-update round trip.

ShowIcon
Cycles four icons every second.

Panel: one Icon control with a variable frame index VP; place the
frames in an ICL group.

Learn: writeVP(iconVp, index).

IconAnimation
Starts and stops an animation icon every four seconds.

Panel: an Animation Icon control. Its description pointer must be a
known VP (DESC_PTR); the stop frame lives at DESC_PTR + 0x06.

Learn: animation control VP (play/stop) and stop-frame selection.

10.2 Text input
TextInput
Reads a string typed on the panel's on-screen keyboard when the user
taps a Text Input control.

Panel: a Text Input control on VP_INPUT (≥ 20 words). A Text
Display on VP_RESULT echoes the string back.

Learn: decoding 2-chars-per-word ASCII, readVP after a touch.

KeyboardInput
Detects keyboard open and close via a “typing flag” VP, then
commits the input when the keyboard closes.

Panel: a Text Input (VP_INPUT), a Text Display (VP_RESULT), and
a flag VP (VP_TYPING_FLAG) that the keyboard control writes 1 to while
open and 0 when the user presses ENTER/ESC.

Learn: state-tracking with a flag VP instead of per-tap callbacks.

QRcodeScannerToLCD
Reads a serial QR/barcode scanner (GM65, Honeywell, etc.) and forwards
the decoded string to a text VP.

Panel: a Text Display (VP_QR_RESULT) and a color VP
(VP_QR_COLOR).

Wiring: scanner TX → Arduino RX (9600 8N1).

Learn: combining an external serial device with the DWIN UART on the
same MCU.

10.3 System
SetReadRTC
Writes a timestamp to the panel's hardware RTC and reads it back,
printing the decoded result.

Panel: hardware RTC chip (some T5L panels have it, some don't —
0xFF reads indicate no chip).

Learn: BCD encoding, 7-byte register block, date/time decoding.

BuzzerLoudness
Ramps the buzzer from 8 to 64 over ~1 second, then silences it, every
five seconds.

Panel: buzzer enabled (some panels require a hardware solder-jumper).

Learn: the buzzer register (page 0x00, reg 0x02).

10.4 Curves
SingleCurvePlotTimeBase
One curve with a runtime-adjustable time base (5 ms – 1000 ms) via
two panel touch buttons. Both static and real-time modes are supported
via a #define.

Panel:

Curve control on VP_CURVE_DATA (buffer) or channel 0 (real-time).

Text Display on VP_TB_TEXT — shows “TB:50ms Win:5.0s”.

Two Touch Buttons on VP_BTN_TB_UP / VP_BTN_TB_DOWN (Upload enabled).

Learn: mode switching, on-panel time-base adjustment, the
0x84 real-time curve format.

MultiCurvePlot
Four curves in static buffer mode, each with its own VP block of
100 points.

Panel: four Curve controls bound to 0x4000, 0x4100, 0x4200,
0x4300.

Waveforms: sine, cosine, AM-modulated sine, square.

Learn: orchestrating multiple DWIN_Curve instances without
blocking.

MultiCurveRealTime
Same four waveforms, but plotted via the real-time 0x84 channel
command. Each sample is one 3-byte frame per channel — ~10 bytes total
per cycle.

Panel: four Curve controls in Real-time mode, channels 0–3.

Learn: the lightest possible curve update path; best for high
sample rates.

MultiCurveMixed
Two static + two real-time curves side-by-side.

Panel:

Curves 1–2 in Buffer mode, VPs 0x4000 / 0x4100.

Curves 3–4 in Real-time mode, channels 0 / 1.

Learn: choosing the right mode per channel based on load.

MultiCurveDashboard
Four static curves + live labels + value-band color cues. Each
label changes color (green/red) based on the channel's current value.

Panel:

Four Curve controls (data VPs 0x4000..0x4300).

Four Text Display controls (0x5100..0x5130) each with a color source
VP (0x5000..0x5003).

Y-min / Y-max VPs for auto-scaling (0x5200, 0x5210, …).

Learn: a complete dashboard pattern — curves, live text, adaptive
colors, axis scaling — all in one sketch.

10.5 Images & video
ShowImageById
Displays a pre-loaded ICL image by ID.

Panel: images loaded into the panel's ICL file with known IDs.

Learn: VP 0x0084 / 0x0085 two-word command.

StreamImage
Procedurally generates an RGB565 test pattern (160×120) and streams it
into an Image Display control.

Panel: Image Display control on VP_IMAGE, configured as
RGB565, 160 × 120 × 2 bytes.

Learn: bulk RGB565 VP writes at 921600 baud.

StreamRawImageToPanel
Streams a raw RGB565 .bin file from SD into an Image Display control.
Fastest path for pre-rendered images.

Panel: Image Display control bound to VP_IMAGE.

SD card: /image.bin in big-endian RGB565.

Learn: SD I/O + VP streaming at scale.

SDcardStreamImage
Streams a single JPEG from SD using the JPEG streaming handshake:

Write 0x5AA5 to VP_JPEG_CTRL.

Write JPEG byte-length to VP_JPEG_LEN (≤ 0xFFFF).

Stream JPEG bytes from VP_JPEG_DATA onward.

Panel: Image Display control configured as JPEG streaming with
handshake VPs 0x5000 / 0x5001 / 0x5002.

Learn: the panel's JPEG streaming protocol.

StreamVideoFromSD
Plays a sequence of JPEG frames (/vid/f0000.jpg, f0001.jpg, …) as
video. Loops back to frame 0 on end-of-sequence.

Panel: same as SDcardStreamImage.

Learn: frame timing, wrap-around, baud budget for 30 fps.

StreamFromServerESP32
ESP32 fetches a JPEG from an HTTP server (image.php?id=1) and forwards
it to the JPEG streaming VPs.

Hardware: ESP32 with WiFi.
Server: see §12.

Learn: HTTPClient + DWIN JPEG handshake.

StreamFromServerTinyGSM
Same as above but over a cellular link using TinyGSM (SIM800,
SIM7000, etc.).

Hardware: ESP32 or MEGA with a TinyGSM-supported modem.
Server: image.php.

Learn: modem AT-command plumbing, HTTP parsing over a raw socket.

StreamVideoFromPHPServer
Consumes a multipart MJPEG stream from PHP (mjpeg.php) and
forwards each JPEG frame to the panel.

Hardware: ESP32 with WiFi.
Server: mjpeg.php reading frames/*.jpg at 10 fps.

Learn: streaming HTTP, JPEG SOI/EOI detection, persistent
connection.

StreamCameraToDwinLcd
ESP32-CAM captures QVGA JPEG frames and forwards them to the panel.
This is the lightest live-video path — no network required.

Hardware: ESP32-CAM (AI-Thinker), DWIN panel.

Learn: esp32-camera integration, frame timing, JPEG handshake at
921600 baud.

10.6 Extra libraries by example
Example	Additional library
SDcardStreamImage, StreamRawImageToPanel, StreamVideoFromSD	SD, SPI (bundled with IDE)
StreamFromServerESP32, StreamVideoFromPHPServer	WiFi, HTTPClient (ESP32)
StreamFromServerTinyGSM	TinyGSM
StreamCameraToDwinLcd	esp32-camera
10.7 Complete example list
text
examples/
├── SendText/
├── ReceiveFromLcdToSerial/
├── SwitchPage/
├── WriteReadRegister/
├── WriteReadPassword/
├── LedControl/
├── SDcardStreamImage/
├── SetReadRTC/
├── ShowImageById/
├── SingleCurvePlotTimeBase/
├── StreamFromServerESP32/
├── StreamFromServerTinyGSM/
├── StreamImage/
├── StreamRawImageToPanel/
├── StreamVideoFromPHPServer/
├── StreamCameraToDwinLcd/
├── BuzzerLoudness/
├── QRcodeScannerToLCD/
├── ShowIcon/
├── IconAnimation/
├── TextInput/
├── KeyboardInput/
├── StreamVideoFromSD/
├── MultiCurvePlot/
├── MultiCurveRealTime/
├── MultiCurveMixed/
└── MultiCurveDashboard/
11. Author protection
Starting with v1.0.2, the library performs a runtime integrity check
on its own author string.

In DWIN_LCD.h:

cpp
#define DWIN_LCD_AUTHOR            "Babatunde Tunasha"
#define DWIN_AUTHOR_EXPECTED_CRC   0x21A5
#define DWIN_AUTHOR_EXPECTED_LEN   17
In DWIN_LCD.cpp — at the top of the constructor:

cpp
if (crc16((const uint8_t *)DWIN_LCD_AUTHOR, DWIN_AUTHOR_EXPECTED_LEN)
        != DWIN_AUTHOR_EXPECTED_CRC) {
    for (;;) { delay(1000); }   // library refuses to work
}
What this means in practice
Scenario	Outcome
Unmodified library	CRC = 0x21A5 ✓ — normal operation
DWIN_LCD_AUTHOR changed	CRC ≠ 0x21A5 — board hangs in the constructor before setup() runs
Both DWIN_LCD_AUTHOR and DWIN_AUTHOR_EXPECTED_CRC changed	Build passes — the guard is bypassed (source is visible)
The check costs one 17-byte CRC at startup — zero runtime overhead
after the constructor.

Verify the CRC manually
cpp
uint16_t actual = dwin.crc16((const uint8_t*)DWIN_LCD_AUTHOR, 17);
Serial.printf("Author CRC: 0x%04X (expected 0x21A5)\n", actual);
(crc16 is private in the current build — if you need to call it
from a sketch, add friend class YourSketchClass; or make it public.)

The value 0x21A5 was computed with the same CRC-16/CCITT-FALSE routine
(poly 0x1021, init 0xFFFF) used by the protocol layer.

12. PHP server files
Place these in /var/www/html/dwin/ on a web server reachable from
the ESP32 or modem.

image.php — serve one JPEG by ID
php
<?php
$id   = isset($_GET['id']) ? (int)$_GET['id'] : 1;
$file = __DIR__ . "/images/img{$id}.jpg";
if (!is_file($file)) { http_response_code(404); exit; }
header('Content-Type: image/jpeg');
header('Content-Length: ' . filesize($file));
header('Cache-Control: no-cache');
readfile($file);
mjpeg.php — multipart MJPEG stream
php
<?php
$dir      = __DIR__ . '/frames';
$boundary = 'dwinframe';
header('Content-Type: multipart/x-mixed-replace; boundary=' . $boundary);
header('Cache-Control: no-cache');
header('Connection: close');
set_time_limit(0);
while (ob_get_level() > 0) @ob_end_flush();
@ob_implicit_flush(true);

while (true) {
    $files = glob($dir . '/*.jpg');
    if (!$files) { usleep(100000); continue; }
    sort($files);
    foreach ($files as $f) {
        $data = @file_get_contents($f);
        if ($data === false) continue;
        echo "--{$boundary}\r\n";
        echo "Content-Type: image/jpeg\r\n";
        echo "Content-Length: " . strlen($data) . "\r\n\r\n";
        echo $data . "\r\n";
        @flush();
        usleep(100000);
    }
}
upload.php — accept a frame via POST
php
<?php
$dir = __DIR__ . '/frames';
if (!is_dir($dir)) @mkdir($dir, 0777, true);
if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_FILES['frame'])) {
    $tmp = $_FILES['frame']['tmp_name'];
    if (is_uploaded_file($tmp) && @exif_imagetype($tmp) === IMAGETYPE_JPEG) {
        $name = sprintf('%s/f%010d.jpg', $dir, (int)round(microtime(true) * 1000));
        if (move_uploaded_file($tmp, $name)) {
            $files = glob($dir . '/*.jpg');
            sort($files);
            while (count($files) > 30) @unlink(array_shift($files));
            echo "OK"; exit;
        }
    }
}
http_response_code(400); echo "Bad request";
Generate frames from an MP4
bash
ffmpeg -i input.mp4 -vf fps=10 -q:v 5 /var/www/html/dwin/frames/f%06d.jpg
13. Troubleshooting
Panel doesn't respond at all
Baud mismatch — confirm panel UART2 baud (System Para) matches DWIN_BAUD.

TX/RX not crossed — swap them.

No common GND — add it.

CRC mismatch — set dwin.setCRC(true) if the panel requires CRC, or disable it in DGUS Tool.

Wrong UART — some panels use UART4 for Modbus, UART2/3 for DGUS.

ESP32 pin conflict — pass RX/TX pins explicitly to Serial2.begin().

Touch events never fire
Touch control's VP is not marked “Upload” in DGUS Tool.

dwin.process() is not called from loop().

Panel and MCU on different baud rates.

Wrong VP — double-check the touch control's variable pointer.

Curves stay flat
0x84 payload missing channel byte — must be 3 bytes {ch, vH, vL}.

Curve control in Buffer mode but sketch sends 0x84 — switch the
panel control to Real-time or use writeVP() / DWIN_Curve.

Curve control in Real-time mode but sketch uses writeVP() — use
plotRealTime() instead.

Y range not set — configure in DGUS Tool or call curveSetRange().

JPEG stream shows garbage or nothing
Handshake VP block not configured as JPEG streaming in DGUS Tool.

Length value wrong — must be bytes (≤ 0xFFFF), not words.

Baud too slow — use ≥ 921600.

Image invalid — verify it starts FF D8 and ends FF D9.

Flash read/write fails
Flash address must be even and outside the GUI/OS region.

Length must be even and > 0.

Poll VP 0x0008 until the high byte clears before assuming done.

Flash has finite erase cycles — don't rewrite the same page more than
~10,000 times.

LEDs don't toggle from panel buttons
Touch button's VP is not marked “Upload”.

VP in the sketch doesn't match the button's variable pointer.

dwin.process() not called from loop().

LED wired without a series resistor.

writeVP() returns false
Panel didn't reply "OK" within 200 ms. Try dwin.setWaitForAck(false).

CRC mismatch — if setCRC(true) is on, panel must also have CRC enabled.

Board hangs silently after upload
Author string was changed — the library's CRC guard has fired.
Restore DWIN_LCD_AUTHOR to "Babatunde Tunasha" (see §11).

14. License
MIT License

Copyright © 2026 Babatunde Tsh

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be included
in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

</div>




