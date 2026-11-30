# DWIN_LCD

**Arduino library for DWIN DGUS / T5L HMI displays.**

`DWIN_LCD` implements the native DWIN serial protocol with a clean,
non-blocking API for text, images, curves, touch events, RTC, LED
control, and NOR-flash storage. It ships with 27 fully working example
sketches covering everything from "hello world" to live camera streaming
and multi-curve dashboards.

**Author:** Babatunde Tsh
**License:** MIT  
**Version:** 1.0.2  
**Compatibility:** Arduino MEGA · ESP32 · ESP8266 · STM32 · RP2040 — any board with a spare hardware serial port

---

## Contents

1. [Features](#features)
2. [Supported hardware](#supported-hardware)
3. [Installation](#installation)
4. [Wiring](#wiring)
5. [Quick start](#quick-start)
6. [API reference](#api-reference)
7. [DWIN_Curve helper](#dwin_curve-helper)
8. [Protocol reference](#protocol-reference)
9. [Examples](#examples)
10. [PHP server files](#php-server-files)
11. [Troubleshooting](#troubleshooting)
12. [License](#license)

---

## Features

| Feature | Details |
|---|---|
| **Native protocol** | Commands `0x80`, `0x81`, `0x82`, `0x83`, `0x84` |
| **Optional CRC** | CRC16-CCITT on TX (poly `0x1021`, init `0xFFFF`) |
| **Non-blocking RX** | Persistent state machine driven by `process()` / `loop()` |
| **Touch callbacks** | Register once; fired on every panel auto-upload frame |
| **Text colors** | RGB565, RGB888, raw 5/6/5, fade transitions |
| **Curves** | Single & multi-channel · static (buffer) & real-time (`0x84`) |
| **Time base** | Runtime-adjustable with on-panel buttons |
| **Image streaming** | JPEG handshake, RGB565 raw dumps, SD, ESP32-CAM, HTTP, MJPEG |
| **Flash storage** | Persistent strings / passwords in the panel's NOR flash |
| **GPIO control** | Drive panel buttons to LEDs / relays via callbacks |
| **Dependencies** | None beyond `Arduino.h` |
| **Portability** | Any board with a spare `HardwareSerial` port |

---

## Supported hardware

| Category | Tested / supported |
|---|---|
| **Panels** | DWIN DMG series · T5L (DGUS II) · DT series (DGUS I) |
| **Boards** | Arduino MEGA · ESP32 · ESP8266 · STM32 (Blue / Black Pill) · RP2040 (Pico) |
| **Serial ports** | Any `HardwareSerial` instance (`Serial1`, `Serial2`, `Serial3`, …) |

> The library takes a `Stream&` and works with **any** stream, but the
> recommended and tested setup is a **dedicated hardware UART** for the
> panel — one UART for the panel, one for USB / debug.

---

## Installation

### Arduino IDE — Library Manager *(once published)*

1. **Sketch → Include Library → Manage Libraries…**
2. Search **`DWIN_LCD`**
3. Click **Install**

### Manual install

1. Clone or download the repository.
2. Copy the folder to your Arduino libraries directory:
   - **Windows:** `Documents/Arduino/libraries/DWIN_LCD/`
   - **macOS:** `~/Documents/Arduino/libraries/DWIN_LCD/`
   - **Linux:** `~/Arduino/libraries/DWIN_LCD/`
3. Restart the Arduino IDE.
4. Include in your sketch:

```cpp
#include <DWIN_LCD.h>
Wiring
text
DWIN panel            Arduino
────────────          ─────────
  TX (UART2) ───────→ RXx
  RX (UART2) ←─────── TXx
  GND        ──────── GND
  5V / 12V   ────→ power supply (per panel spec)
Cross TX / RX and share GND.

Most T5L panels use 3.3 V logic — use a level shifter if your board is 5 V.

Choosing a hardware serial port
Board	                     Available UARTs	        Suggested port for DWIN
Arduino MEGA 2560	         Serial (USB) ·            Serial1 · Serial2 · Serial3	Serial1 or Serial2
Arduino Due	               SerialUSB ·               Serial1 · Serial2 · Serial3	Serial1
Arduino Zero / MKR	      SerialUSB ·               Serial1	Serial1
ESP32	Serial (USB) ·       Serial1 (custom pins) ·   Serial2 (custom pins)	Serial2 (e.g. GPIO 16/17)
ESP8266 (NodeMCU / Wemos)	Serial (USB) ·            Serial1 (TX only)	Use a board with a second full UART, or run at 115200 on Serial with debug off
STM32 (Blue / Black Pill) 	Serial (USB) ·            Serial1–Serial6	Serial2 or Serial3
RP2040 (Pico)	            Serial (USB) ·            Serial1 · Serial2	Serial2 (e.g. GPIO 8/9)
Arduino UNO / Nano: these boards have no spare hardware UART.
They are not recommended for this library because only one
full-duplex UART exists (shared with USB). Use a MEGA, ESP32, STM32,
or RP2040 instead.

Recommended baud rates
Use case	Baud
Text · touch · icons · RTC · flash · LEDs	9600
Curves — real-time	   115200
Curves — static redraw	115200 – 921600
JPEG images · SD video	≥115200 (921600 on T5L)
MJPEG · camera stream	921600
The panel and the sketch must use the same baud rate
(System Para → Baud on the panel).

Example wiring (Arduino MEGA)
text
MEGA pin 19 (RX1)  ←──  DWIN TX (UART2)
MEGA pin 18 (TX1)  ──→  DWIN RX (UART2)
MEGA GND           ──── DWIN GND
                        DWIN 5V / 12V from external supply
Example wiring (ESP32)
cpp
#define DWIN_RX_PIN 16
#define DWIN_TX_PIN 17
Serial2.begin(9600, SERIAL_8N1, DWIN_RX_PIN, DWIN_TX_PIN);
text
ESP32 GPIO 16 (RX2) ←──  DWIN TX (UART2)
ESP32 GPIO 17 (TX2) ──→  DWIN RX (UART2)
ESP32 GND           ──── DWIN GND
Quick start
cpp
#include <DWIN_LCD.h>

DWIN_LCD dwin(Serial1);          // MEGA: use Serial1; ESP32: use Serial2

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
Important: The library takes a Stream&. You must call SerialX.begin(baud) yourself.
dwin.begin() only stores the baud for reference.

API reference
Constructor & setup
cpp
DWIN_LCD(Stream &serial, long baud = 9600);

void begin(long baud = 9600);       // store baud
void setCRC(bool enable);           // default: false
void setWaitForAck(bool enable);    // default: true
void flushInput();                  // discard pending RX bytes
Touch callbacks
cpp
typedef void (*DWINTouchCallback)(uint16_t vp, uint16_t value);

void attachTouchCallback(DWINTouchCallback cb);
void process();                     // call from loop()
inline void loop();                 // alias for process()
process() is non-blocking; it returns immediately if no byte is waiting.
The callback fires on every 0x83 auto-upload frame the panel sends.

Panel setup: mark the touch control's VP as "Upload" in DGUS Tool.

Register access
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
VP access
cpp
bool     writeVP(uint16_t vp, const uint16_t *data, uint16_t len);
bool     writeVP(uint16_t vp, uint16_t value);
uint16_t readVP (uint16_t vp, uint16_t len, uint16_t *out);
writeVP() chunks internally into frames of ≤120 words, so any length up
to 65535 words is safe.

High-level helpers
cpp
bool setBacklight(uint8_t level);
bool setPage(uint16_t page);                        // VP 0x0084
bool writeString(uint16_t vp, const char *str);     // ASCII, null-padded
bool writeNumber(uint16_t vp, int32_t value);       // 32-bit signed, 2 words
bool writeNumber(uint16_t vp, uint32_t value);      // 32-bit unsigned, 2 words
bool writeFloat(uint16_t vp, float value);          // IEEE-754, 2 words
Text colors
cpp
bool setTextColor(uint16_t colorVp, uint16_t color565);
bool setTextColorRGB(uint16_t colorVp, uint8_t r, uint8_t g, uint8_t b);
bool setTextColor565(uint16_t colorVp, uint8_t r5, uint8_t g6, uint8_t b5);
bool writeStringColored(uint16_t strVp, uint16_t colorVp,
                        const char *str, uint16_t color565);
void fadeTextColor(uint16_t colorVp, uint16_t fromColor, uint16_t toColor,
                   uint16_t durationMs, uint16_t steps = 16);
Each Text Display control needs a color source VP. Write an RGB565
word to change the color at runtime.

Curves
cpp
bool curveAddPoint   (uint16_t curveVp, uint16_t value);
bool curveAddPoint8  (uint16_t curveVp, uint8_t  value);
bool curveAddPoints  (uint16_t curveVp, const uint16_t *values, uint16_t count);
bool curveAddPoints8 (uint16_t curveVp, const uint8_t  *values, uint16_t count);
bool curveClear      (uint16_t curveVp, uint16_t pointCount);
bool curveSetRange   (uint16_t minVp, uint16_t maxVp,
                      uint16_t minValue, uint16_t maxValue);
Real-time scroll mode (0x84) — send one 3-byte frame per point:

cpp
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = {
    channel,
    (uint8_t)(value >> 8),
    (uint8_t)(value & 0xFF)
  };
  dwin.sendFrame(0x84, payload, 3);
}
0x84 ≠ 0x82.
0x84 plots on a channel (0–7); 0x82 writes a word to a VP.
They are not interchangeable.

Color constants
cpp
DWIN_BLACK     DWIN_WHITE     DWIN_RED       DWIN_GREEN
DWIN_BLUE      DWIN_YELLOW    DWIN_CYAN      DWIN_MAGENTA
DWIN_ORANGE    DWIN_GRAY      DWIN_LIGHTGRAY DWIN_DARKGRAY
DWIN_BROWN     DWIN_PINK      DWIN_PURPLE    DWIN_LIME
DWIN_NAVY      DWIN_TEAL      DWIN_GOLD      DWIN_SILVER
Convert from 8-bit RGB:

cpp
uint16_t c  = DWIN_RGB565(255, 128, 0);      // orange
uint16_t cr = DWIN_RGB565_RAW(31, 32, 0);    // same, raw 5/6/5
DWIN_Curve helper
Manages a rolling window of points on the Arduino side and redraws
the curve to a data VP. Used for static / buffer mode.

cpp
DWIN_Curve curve(dwin, curveVp, maxPoints);

curve.begin();                    // allocate in setup()
curve.push(value);                // append a point
curve.setAutoRedraw(true|false);  // true = static, false = real-time
curve.redraw();                   // force full redraw
curve.clear();                    // zero the curve
curve.count(); curve.point(i);
curve.minValue(); curve.maxValue();
Method	Behaviour
setAutoRedraw(true)	Full window redrawn on every push() — buffer mode
setAutoRedraw(false)	Only the new point sent — real-time scroll mode
Protocol reference
Frame layout
text
┌────┬────┬──────┬─────┬────────────┬───────┐
│5Ah │A5h │ Byte │ Cmd │   Payload  │ CRC16 │
│    │    │Count │     │  (0..N)    │  opt. │
└────┴────┴──────┴─────┴────────────┴───────┘
              │
              └── = 1 (cmd) + payload [+2 if CRC]
Commands
Cmd	Name	Payload	Response
0x80	Write register	page reg data…	"OK" / "NG"
0x81	Read register	page reg N	page reg N data…
0x82	Write VP	vpH vpL nH nL data…	"OK" / "NG"
0x83	Read VP	vpH vpL nH nL	vpH vpL nH nL data…
0x84	Write curve	channel vH vL	— (fire and forget)
Common VP addresses
VP	Purpose
0x0008	NOR flash read/write command (NOR_FLASH_RW_CMD)
0x0084 / 0x0085	Page / pre-loaded image switch (0x5A01, ID)
0x0016	Default touch report (if not using callback)
0x0080	System reset
0x00E0	Current page (read back)
Touch auto-upload frame
When a touch control's VP is marked "Upload", the panel pushes:

text
5A A5 06 83 <VPH> <VPL> 02 <VALH> <VALL>
         ↑  ↑            ↑  ↑
       cmd  VP           1-byte length  value
dispatchFrame() also accepts the standard read-response form
(5A A5 08 83 <VP> <N=00 02> <VAL>), so both DGUS I and T5L variants
work with no configuration change.

NOR flash interface (VP 0x0008)
Writes and reads pass through VP 0x0008 as a 4-word command:

text
Word 0 (D7)   : Mode   – 0x5A = read, 0xA5 = write
Word 1 (D6:4) : Flash address (18-bit, must be even)
Word 2 (D3:2) : Variable-space address (even)
Word 3 (D1:0) : Length in words (even)
Operation completes when the high byte of VP 0x0008 clears to 0x00.

Examples
All sketches live under examples/. Each has a CONFIGURATION block
at the top — edit VPs, baud, and pins there to match your DGUS project.

Basic I/O
Example	Description
SendText	Write text, numbers, floats, and colored text.
ReceiveFromLcdToSerial	Forward every touch event to Serial.
SwitchPage	Cycle pages with VP 0x0084.
WriteReadRegister	Write/read backlight, buzzer, and RTC control registers; verifies round-trip values.
WriteReadPassword	Store a password string in the panel's on-chip NOR flash and read it back.
LedControl	Turn 4 LEDs on/off from panel buttons; mirror state to panel icons.
ShowIcon	Select an icon by index from an ICL group.
IconAnimation	Play / stop an animation icon.
Text input
Example	Description
TextInput	Read a string committed on the on-screen keyboard.
KeyboardInput	Track keyboard open / close via a "typing flag" VP.
QRcodeScannerToLCD	Forward a serial QR / barcode scanner to a text VP.
RTC & system
Example	Description
SetReadRTC	Read / write the panel's hardware RTC.
BuzzerLoudness	Ramp the buzzer / loudness register.
Curves
Example	Description
SingleCurvePlotTimeBase	One curve with runtime-adjustable time base via on-panel buttons.
MultiCurvePlot	4 curves in static buffer mode.
MultiCurveRealTime	4 curves in real-time scroll mode (0x84).
MultiCurveMixed	2 static + 2 real-time curves side-by-side.
MultiCurveDashboard	4 curves + live labels + value-band color cues.
Images & video
Example	Description
ShowImageById	Display a pre-loaded ICL image by ID.
StreamImage	Procedurally generate an RGB565 image and push it to a VP.
StreamRawImageToPanel	Stream a raw RGB565 .bin from SD.
SDcardStreamImage	Stream a JPEG from SD via the JPEG VP handshake.
StreamVideoFromSD	Play /vid/fNNNN.jpg frames from SD as video.
StreamFromServerESP32	Fetch a JPEG over WiFi (ESP32).
StreamFromServerTinyGSM	Fetch a JPEG over cellular (SIM800 / SIM7000).
StreamVideoFromPHPServer	Consume a multipart MJPEG stream from PHP.
StreamCameraToDwinLcd	ESP32-CAM → DWIN live video.
Extra libraries required
Example	Extra library
SDcardStreamImage · StreamRawImageToPanel · StreamVideoFromSD	SD, SPI (bundled)
StreamFromServerESP32 · StreamVideoFromPHPServer	WiFi, HTTPClient (ESP32)
StreamFromServerTinyGSM	TinyGSM
StreamCameraToDwinLcd	esp32-camera
PHP server files
Place these in /var/www/html/dwin/ on a web server reachable by the
ESP32 or modem.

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
Troubleshooting
Panel shows nothing / doesn't respond
Baud mismatch — confirm panel UART2 baud (System Para) matches DWIN_BAUD.

TX / RX not crossed — swap them.

No common GND — add it.

CRC enabled on panel but not in sketch — dwin.setCRC(true) or disable CRC in DGUS Tool.

Wrong UART — some panels use UART4 for Modbus, UART2/3 for DGUS.

Wrong pins on ESP32 — pass RX / TX pins to Serial2.begin().

Touch events never fire
Touch control's VP is not marked "Upload" in DGUS Tool.

dwin.process() is not called from loop().

Panel and MCU on different baud rates.

Wrong VP — check the touch control's variable pointer.

Curves stay flat
0x84 payload missing channel byte — must be 3 bytes {ch, vH, vL}.

Curve control in buffer mode but sending 0x84 — switch to real-time, or use writeVP() / DWIN_Curve.

Curve control in real-time mode but using writeVP() — use plotRealTime() instead.

Y range not set — set it in DGUS Tool or curveSetRange().

JPEG stream shows garbage or nothing
Handshake VP block not configured as JPEG streaming in DGUS Tool.

Length value wrong — must be bytes, not words, and ≤ 0xFFFF.

Baud too slow — bump to 921600.

Image is not valid JPEG — verify it starts FF D8 and ends FF D9.

Flash read / write fails
Flash address must be even and outside the GUI / OS region.

Length must be even and > 0.

Poll VP 0x0008 until the high byte clears before assuming done.

Don't write to the same flash page more than ~10,000 times — flash has finite erase cycles.

LEDs don't toggle from panel buttons
Touch button's VP is not marked "Upload" in DGUS Tool.

VP address in the sketch doesn't match the button's variable pointer.

dwin.process() not called in loop().

LED wired without a series resistor, or pin does not match LED_x in the sketch.

writeVP() returns false
Panel didn't reply "OK" within 200 ms — try dwin.setWaitForAck(false).

CRC mismatch — if setCRC(true) is on, panel must also have CRC enabled.

Credits
DWIN DGUS II / T5L documentation — protocol reference

Babatunde Tsh — library design, API, and examples

Community contributors — bug reports, feature requests, cross-board testing

License
MIT License

Copyright © 2026 Babatunde Tsh

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

**THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
