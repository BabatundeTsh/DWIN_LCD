
<div align="center">
   
# DWIN_LCD

**Arduino library for DWIN DGUS / T5L HMI displays**

[![Version](https://img.shields.io/badge/version-1.0.2-blue.svg)](https://github.com/your-username/DWIN_LCD)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/author-Babatunde%20Tsh-purple.svg)](https://github.com/your-username)
[![Arduino](https://img.shields.io/badge/Arduino-MEGA%20%7C%20ESP32%20%7C%20STM32%20%7C%20RP2040-teal.svg)](https://www.arduino.cc)
[![Examples](https://img.shields.io/badge/examples-27-brightgreen.svg)](#-examples)

</div>



**A complete Arduino library for DWIN DGUS / T5L HMI displays.**

## Author

**Babatunde Tsh**

- 📧 Email: Babatunadg@gmail.com
- 🔗 GitHub: [BabatundeTsh](https://github.com/BabatundeTsh)
- 📦 Repository: [DWIN_LCD](https://github.com/BabatundeTsh/DWIN_LCD)

---

 
<div align="center">





# DWIN_LCD

**Arduino Library for DWIN DGUS / T5L HMI Displays**

[![Version](https://img.shields.io/badge/version-1.0.2-blue.svg)](https://github.com/BabatundeTsh/DWIN_LCD)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Author](https://img.shields.io/badge/author-Babatunde%20Tsh-purple.svg)](https://github.com/BabatundeTsh)
[![Arduino](https://img.shields.io/badge/Arduino-MEGA%20%7C%20ESP32%20%7C%20STM32%20%7C%20RP2040-teal.svg)](https://www.arduino.cc)
[![Examples](https://img.shields.io/badge/examples-27-brightgreen.svg)](#10-examples)

</div>

`DWIN_LCD` is a complete Arduino library for DWIN DGUS / T5L HMI displays. It implements the native DWIN serial protocol through a clean, non-blocking API.

The library provides text and color control, curves, touch events, RTC access, NOR-flash storage, GPIO control, and JPEG/RGB565 image streaming.

It also includes **27 ready-to-run example sketches** covering common HMI applications.

| Information | Details |
|---|---|
| Version | 1.0.2 |
| Author | Babatunde Tsh |
| License | MIT |
| Supported boards | MEGA, ESP32, ESP8266, STM32, RP2040 |
| Supported panels | DWIN DMG, T5L (DGUS II), DT (DGUS I) |

---

## Table of Contents

1. [Overview](#1-overview)
2. [Features](#2-features)
3. [Supported Hardware](#3-supported-hardware)
4. [Installation](#4-installation)
5. [Wiring](#5-wiring)
6. [Quick Start](#6-quick-start)
7. [API Reference](#7-api-reference)
8. [DWIN_Curve Helper](#8-dwin_curve-helper)
9. [Protocol Reference](#9-protocol-reference)
10. [Examples](#10-examples)
11. [PHP Server Files](#11-php-server-files)
12. [Troubleshooting](#12-troubleshooting)
13. [License](#13-license)

---

## 1. Overview

DWIN panels communicate with a host microcontroller over UART using a compact binary protocol (`0x80`–`0x84`).

The display handles graphics, fonts, icons, curve controls, and JPEG decoding. The microcontroller sends variable-pointer (VP) commands to update display elements.

A single 16-bit word can update a text field, change a color, plot a curve point, or switch a page.

`DWIN_LCD` provides a familiar Arduino interface:

```cpp
dwin.writeString(0x2000, "Hello DWIN!");
dwin.setTextColor(0x3000, DWIN_GREEN);
dwin.writeVP(0x4000, 512);
```

The library uses a non-blocking receive parser and touch callbacks, allowing your Arduino `loop()` to remain responsive.

## 2. Features

| Category | Capability |
|---|---|
| Protocol | Commands `0x80`, `0x81`, `0x82`, `0x83`, `0x84` |
| Framing | `5A A5` frame format with optional CRC16-CCITT |
| I/O | Text, numbers, floats, RGB565 colors, fade transitions |
| Touch | Callback-based touch events from uploaded VP values |
| Curves | Single and multi-channel; static and real-time |
| Time base | Runtime-adjustable time base |
| Images | ICL image-by-ID, RGB565 VP dumps, JPEG streaming |
| Storage | Persistent strings in panel NOR flash |
| GPIO | Panel buttons controlling LEDs and relays |
| RTC | Read and write the panel's hardware clock |
| Dependencies | Only `Arduino.h` required for core functionality |
| Portability | Works with boards providing a suitable hardware UART |

## 3. Supported Hardware

### 3.1 Supported DWIN Panels

| Panel Family | Support |
|---|---|
| T5L (DGUS II) | Full support — recommended |
| DMG series | Full support |
| DT series (DGUS I) | Full support; some controls use DGUS I layouts |

### 3.2 Supported Microcontrollers

| Board | Available UARTs | Recommended Port |
|---|---|---|
| Arduino MEGA 2560 | Serial1, Serial2, Serial3 | Serial1 or Serial2 |
| Arduino Due | Serial1, Serial2, Serial3 | Serial1 |
| Arduino Zero / MKR | Serial1 | Serial1 |
| ESP32 | Serial1, Serial2 | Serial2 (GPIO 16/17) |
| ESP8266 | Serial1 (TX only) | Not recommended |
| STM32 Blue Pill / Black Pill | Serial1–Serial6 | Serial2 or Serial3 |
| RP2040 (Pico) | Serial1, Serial2 | Serial2 (GPIO 8/9) |

**Important:** Arduino UNO, Nano, and ESP8266 do not provide a fully spare hardware UART suitable for this application. Their UART resources may be shared with USB or have limited functionality.

For reliable full-duplex communication, use an Arduino MEGA, ESP32, STM32, or RP2040.

### 3.3 Recommended Baud Rates

| Application | Recommended Baud Rate |
|---|---:|
| Text, touch, icons, RTC, flash, LEDs | 9600 |
| Real-time curves (`0x84`) | 115200 |
| Static curve redraw | 115200–921600 |
| JPEG images and SD video | ≥115200, ideally 921600 |
| MJPEG and camera streaming | 921600 |

The display and Arduino must use the same baud rate. Configure the panel through **System Para → Baud** in DGUS Tool.

## 4. Installation

### 4.1 Arduino IDE Library Manager

1. Open Arduino IDE.
2. Select **Sketch → Include Library → Manage Libraries**.
3. Search for `DWIN_LCD`.
4. Select the library and click **Install**.

### 4.2 Manual Installation

Clone the repository into your Arduino libraries directory:

```bash
cd ~/Documents/Arduino/libraries
git clone https://github.com/BabatundeTsh/DWIN_LCD.git
```

On Windows, the library directory is normally:

```text
%USERPROFILE%\Documents\Arduino\libraries
```

Restart Arduino IDE after installation.

Include the library:

```cpp
#include "DWIN_LCD.h"
```

### 4.3 Compile-Time Version Banner

The library prints a version banner during compilation:

```text
======================================================
  DWIN_LCD  v1.0.2  by Babatunde Tsh
  Arduino library for DWIN DGUS / T5L HMI displays
======================================================
```

## 5. Wiring

### 5.1 Basic UART Connection

| DWIN Panel | Arduino |
|---|---|
| TX (UART2) | RX |
| RX (UART2) | TX |
| GND | GND |
| 5V / 12V | External supply according to panel specifications |

**Important wiring notes:**

- Cross TX and RX connections.
- Connect the panel GND to Arduino GND.
- Use an external power supply suitable for the panel.
- Most T5L panels use 3.3 V logic. Use an appropriate level shifter when connecting to 5 V boards.

### 5.2 Arduino MEGA Connection

```text
MEGA pin 19 (RX1)  ←──  DWIN TX (UART2)
MEGA pin 18 (TX1)  ──→  DWIN RX (UART2)
MEGA GND           ──── DWIN GND
```

### 5.3 ESP32 Connection

```cpp
#define DWIN_RX_PIN 16
#define DWIN_TX_PIN 17

Serial2.begin(9600, SERIAL_8N1, DWIN_RX_PIN, DWIN_TX_PIN);
```

Wiring:

```text
ESP32 GPIO 16 (RX2) ←── DWIN TX (UART2)
ESP32 GPIO 17 (TX2) ──→ DWIN RX (UART2)
ESP32 GND           ──── DWIN GND
```

## 6. Quick Start

The following example demonstrates basic initialization, text output, backlight control, page selection, and touch callbacks.

```cpp
#include "DWIN_LCD.h"

DWIN_LCD dwin(Serial1);

void onTouch(uint16_t vp, uint16_t value) {
  Serial.print("Touch 0x");
  Serial.print(vp, HEX);
  Serial.print(" = ");
  Serial.println(value);
}

void setup() {
  Serial.begin(115200);

  Serial1.begin(9600);

  dwin.begin(9600);
  dwin.attachTouchCallback(onTouch);

  dwin.setBacklight(48);
  dwin.setPage(0);
  dwin.writeString(0x2000, "Hello DWIN!");
}

void loop() {
  dwin.process();
}
```

**Important:** The library accepts a `Stream&`. You must initialize the serial port yourself using `SerialX.begin(baud)`. The `dwin.begin()` method records the baud rate; it does not initialize the hardware UART.

## 7. API Reference

### 7.1 Constructor and Setup

```cpp
DWIN_LCD(Stream &serial, long baud = 9600);

void begin(long baud = 9600);
void setCRC(bool enable);
void setWaitForAck(bool enable);
void flushInput();

static const char* version();
static const char* author();
```

- `setCRC()` enables or disables CRC16-CCITT. Default: `false`.
- `setWaitForAck()` enables or disables acknowledgement waiting. Default: `true`.
- `flushInput()` clears pending input.
- `version()` returns the library version.
- `author()` returns the author string.

### 7.2 Touch Callbacks

```cpp
typedef void (*DWINTouchCallback)(uint16_t vp, uint16_t value);

void attachTouchCallback(DWINTouchCallback cb);
void process();
inline void loop();
```

Call `process()` from your Arduino `loop()`.

The parser processes received data and invokes the callback for each auto-uploaded `0x83` frame. It retains parser state across calls, allowing partial frames to be received over multiple loop iterations.

**Panel configuration:** Every touch control must have its VP marked as **Upload** in DGUS Tool.

### 7.3 Register Access

```cpp
bool writeRegister(uint8_t page, uint8_t reg,
                   const uint8_t *data, uint8_t len);

bool writeRegister(uint8_t page, uint8_t reg,
                   uint8_t value);

uint8_t readRegister(uint8_t page, uint8_t reg,
                     uint8_t len, uint8_t *out);
```

Common registers:

| Register | Page | Address | Purpose |
|---|---:|---:|---|
| Backlight | `0x00` | `0x01` | 0 = off, 1–64 = brightness |
| Buzzer / loudness | `0x00` | `0x02` | 0 = off, 1–64 = duty |
| RTC read | `0x00` | `0x10` | 7 BCD bytes: YY MM DD HH MM SS WK |
| RTC write | `0x00` | `0x9C` | Same layout |

### 7.4 Variable Pointer (VP) Access

```cpp
bool writeVP(uint16_t vp, const uint16_t *data,
             uint16_t len);

bool writeVP(uint16_t vp, uint16_t value);

uint16_t readVP(uint16_t vp, uint16_t len,
                uint16_t *out);
```

`writeVP()` internally divides large writes into frames of up to 120 words. A single call can therefore transmit multiple DWIN frames.

### 7.5 High-Level Helpers

```cpp
bool setBacklight(uint8_t level);
bool setPage(uint16_t page);

bool writeString(uint16_t vp, const char *str);

bool writeNumber(uint16_t vp, int32_t value);
bool writeNumber(uint16_t vp, uint32_t value);

bool writeFloat(uint16_t vp, float value);
```

| Function | Description |
|---|---|
| `setBacklight()` | Sets display brightness |
| `setPage()` | Changes the active page through VP `0x0084` |
| `writeString()` | Writes ASCII text, NUL-padded |
| `writeNumber()` | Writes a 32-bit signed or unsigned number |
| `writeFloat()` | Writes a 32-bit IEEE-754 float |

### 7.6 Text Color Control

```cpp
bool setTextColor(uint16_t colorVp, uint16_t color565);

bool setTextColorRGB(uint16_t colorVp,
                     uint8_t r, uint8_t g, uint8_t b);

bool setTextColor565(uint16_t colorVp,
                     uint8_t r5, uint8_t g6, uint8_t b5);

bool writeStringColored(uint16_t strVp,
                        uint16_t colorVp,
                        const char *str,
                        uint16_t color565);

void fadeTextColor(uint16_t colorVp,
                   uint16_t from,
                   uint16_t to,
                   uint16_t durationMs,
                   uint16_t steps = 16);
```

Each Text Display control must have a color source VP assigned in DGUS Tool. Write an RGB565 value to that VP to change the text color at runtime.

### 7.7 Curve Functions

```cpp
bool curveAddPoint(uint16_t curveVp, uint16_t value);

bool curveAddPoint8(uint16_t curveVp, uint8_t value);

bool curveAddPoints(uint16_t curveVp,
                    const uint16_t *values,
                    uint16_t count);

bool curveAddPoints8(uint16_t curveVp,
                     const uint8_t *values,
                     uint16_t count);

bool curveClear(uint16_t curveVp, uint16_t pointCount);

bool curveSetRange(uint16_t minVp,
                   uint16_t maxVp,
                   uint16_t minValue,
                   uint16_t maxValue);
```

#### Real-Time Curve Plotting (`0x84`)

Real-time curve plotting sends one 3-byte payload per point per channel.

```cpp
void plotRealTime(uint8_t channel, uint16_t value) {
  uint8_t payload[3] = {
    channel,
    (uint8_t)(value >> 8),
    (uint8_t)(value & 0xFF)
  };

  dwin.sendFrame(0x84, payload, 3);
}
```

**Important: `0x84` and `0x82` are different commands.**

- `0x84` plots a point on a real-time curve channel (0–7).
- `0x82` writes data to a variable pointer.

They are not interchangeable.

### 7.8 Color Constants

| Macro | RGB565 |
|---|---:|
| `DWIN_BLACK` | `0x0000` |
| `DWIN_WHITE` | `0xFFFF` |
| `DWIN_RED` | `0xF800` |
| `DWIN_GREEN` | `0x07E0` |
| `DWIN_BLUE` | `0x001F` |
| `DWIN_YELLOW` | `0xFFE0` |
| `DWIN_CYAN` | `0x07FF` |
| `DWIN_MAGENTA` | `0xF81F` |
| `DWIN_ORANGE` | `0xFD20` |
| `DWIN_GRAY` | `0x8410` |
| `DWIN_LIGHTGRAY` | `0xC618` |
| `DWIN_DARKGRAY` | `0x4208` |
| `DWIN_BROWN` | `0xA145` |
| `DWIN_PINK` | `0xF81F` |
| `DWIN_PURPLE` | `0x781F` |
| `DWIN_LIME` | `0x07E0` |
| `DWIN_NAVY` | `0x000F` |
| `DWIN_TEAL` | `0x0410` |
| `DWIN_GOLD` | `0xFEA0` |
| `DWIN_SILVER` | `0xC618` |

Convert 8-bit RGB values to RGB565:

```cpp
uint16_t c  = DWIN_RGB565(255, 128, 0);
uint16_t cr = DWIN_RGB565_RAW(31, 32, 0);
```

## 8. DWIN_Curve Helper

`DWIN_Curve` maintains a rolling window of samples on the Arduino side and redraws the entire window to a data VP. It is designed for static or buffer-mode curves.

### Usage

```cpp
DWIN_Curve curve(dwin, curveVp, maxPoints);

curve.begin();

curve.push(value);

curve.setAutoRedraw(true);
curve.redraw();
curve.clear();

curve.count();
curve.point(i);

curve.minValue();
curve.maxValue();
```

### Auto-Redraw Behaviour

| Setting | Behaviour |
|---|---|
| `setAutoRedraw(true)` | Redraws the entire window after every `push()`; buffer mode |
| `setAutoRedraw(false)` | Sends only the new point; real-time mode |

The helper also tracks minimum and maximum values, allowing automatic scaling of the panel's Y-axis through `curveSetRange()`.

## 9. Protocol Reference

### 9.1 Frame Layout

```text
┌────┬────┬──────┬─────┬────────────┬───────┐
│ 5A │ A5 │ Byte │ Cmd │  Payload   │ CRC16 │
│    │    │ Count│     │  (0..N)    │ opt.  │
└────┴────┴──────┴─────┴────────────┴───────┘
              │
              └── = 1 (cmd) + payload [+2 if CRC]
```

### 9.2 Commands

| Command | Name | Payload | Response |
|---|---|---|---|
| `0x80` | Write register | page, reg, data… | OK / NG |
| `0x81` | Read register | page, reg, N | page, reg, N, data… |
| `0x82` | Write VP | vpH, vpL, nH, nL, data… | OK / NG |
| `0x83` | Read VP | vpH, vpL, nH, nL | VP data |
| `0x84` | Write curve | channel, vH, vL | Fire-and-forget |

### 9.3 Common VPs

| VP | Purpose |
|---|---|
| `0x0008` | NOR flash read/write command (`NOR_FLASH_RW_CMD`) |
| `0x0084` / `0x0085` | Page / pre-loaded image switch (`0x5A01`, ID) |
| `0x0016` | Default touch report (if not using callback) |
| `0x0080` | System reset |
| `0x00E0` | Current page (read back) |

### 9.4 Touch Auto-Upload

When a touch control's VP is marked **Upload**, the panel sends:

```text
5A A5 06 83 <VPH> <VPL> 02 <VALH> <VALL>
         ↑  ↑            ↑  ↑
        cmd VP           length value
```

`dispatchFrame()` also accepts the standard read-response form:

```text
5A A5 08 83 <VP> <N=00 02> <VAL>
```

This supports DGUS I and T5L variants without configuration changes.

### 9.5 NOR Flash Interface (VP `0x0008`)

The NOR flash interface uses a 4-word command:

| Word | Bits | Description |
|---|---|---|
| Word 0 | D7 | Mode: `0x5A` = read, `0xA5` = write |
| Word 1 | D6:4 | Flash address (18-bit, even) |
| Word 2 | D3:2 | Variable-space address (even) |
| Word 3 | D1:0 | Length in words (even) |

The operation is complete when the high byte of VP `0x0008` clears to `0x00`.

## 10. Examples

All sketches are located in the `examples/` directory.

Each example follows a common structure:

- A configuration block containing tunable constants such as VPs, baud rates, pins, and timings.
- A `setup()` function that initializes the panel and hardware.
- A `loop()` function that calls `dwin.process()` on every iteration.

### 10.1 Basic I/O and UI

**SendText**

Writes an ASCII string, a 32-bit integer, and a float to separate text VPs. It also demonstrates colored text using `writeStringColored()`. A rolling millisecond counter updates the first VP every second.

Panel configuration:

- Three Text Display controls on `0x2000`, `0x2010`, and `0x2020`.
- A color VP (`0x3000`) bound to the third control.

Learn: `writeString()`, `writeNumber()`, `writeFloat()`, and `writeStringColored()`.

**ReceiveFromLcdToSerial**

Forwards every touch event to the serial console.

Panel configuration: Any touch control with its VP marked **Upload**.

Learn: `attachTouchCallback()` and `process()`.

Example callback:

```cpp
void onTouch(uint16_t vp, uint16_t value) {
  Serial.print("Touch 0x");
  Serial.print(vp, HEX);
  Serial.print(" = ");
  Serial.println(value);
}
```

**SwitchPage**

Cycles through pages 0, 1, 2, and 3 every three seconds.

Panel configuration: Four pages, each with the same page-transition control.

Learn: `setPage()` and the page-switch command.

**WriteReadRegister**

Writes and reads back three system registers:

- Backlight: page `0x00`, register `0x01`.
- Buzzer: page `0x00`, register `0x02`.
- RTC block: 7 bytes at register `0x9C` / `0x10`.

Prints PASS/FAIL for each round trip.

Panel configuration: No additional setup required; these registers are built into the DGUS firmware.

Learn: `writeRegister()`, `readRegister()`, multi-byte writes, BCD encoding, and ACK parsing.

**WriteReadPassword**

Stores a password string in the panel's on-chip NOR flash and reads it back after a simulated power cycle.

Panel configuration: No additional setup required; VP `0x0008` is a built-in interface.

Learn: NOR flash command structure, status polling, and packing two characters per word.

Example:

```cpp
uint16_t cmd[4] = {
  0xA5,
  0x00,
  flashAddr & 0xFFFF,
  wordLen
};

dwin.writeVP(0x0008, cmd, 4);

// Poll VP 0x0008 until high byte == 0x00
```

**LedControl**

Toggles four physical LEDs from panel buttons and mirrors each LED's state to an on-screen icon.

Panel configuration:

- Four Touch Buttons: `0x1000`–`0x1003`, Upload enabled.
- Four Icon controls: `0x1100`–`0x1103`, 2-frame ICL group.

Wiring: Each LED connects through a 220 Ω resistor to pins 2, 3, 4, and 5.

Learn: Touch callback → GPIO → VP update.

**ShowIcon**

Cycles four icons every second.

Panel configuration: One Icon control with a variable frame-index VP. Place the frames in an ICL group.

Learn: `writeVP(iconVp, index)`.

**IconAnimation**

Starts and stops an animation icon every four seconds.

Panel configuration: An Animation Icon control. Its description pointer must be a known VP (`DESC_PTR`); the stop frame is located at `DESC_PTR + 0x06`.

Learn: Animation control VP and stop-frame selection.

### 10.2 Text Input

**TextInput**

Reads a string typed on the panel's on-screen keyboard when the user taps a Text Input control.

Panel configuration:

- Text Input control on `VP_INPUT` (at least 20 words).
- Text Display control on `VP_RESULT` to echo the string.

Learn: Decoding two ASCII characters per word and reading a VP after a touch event.

**KeyboardInput**

Detects keyboard open and close through a typing-flag VP, then commits the input when the keyboard closes.

Panel configuration:

- Text Input on `VP_INPUT`.
- Text Display on `VP_RESULT`.
- Flag VP (`VP_TYPING_FLAG`) set to 1 while the keyboard is open and 0 when ENTER/ESC is pressed.

Learn: State tracking with a flag VP instead of per-tap callbacks.

**QRcodeScannerToLCD**

Reads a serial QR/barcode scanner (GM65, Honeywell, etc.) and forwards the decoded string to a text VP.

Panel configuration:

- Text Display on `VP_QR_RESULT`.
- Color VP on `VP_QR_COLOR`.

Wiring: Scanner TX → Arduino RX (9600 8N1).

Learn: Combining an external serial device with the DWIN UART on the same MCU.

### 10.3 System

**SetReadRTC**

Writes a timestamp to the panel's hardware RTC and reads it back, printing the decoded result.

Panel configuration: Hardware RTC chip. Some T5L panels have one; others do not. Reads of `0xFF` indicate that no chip is present.

Learn: BCD encoding, 7-byte register block, and date/time decoding.

**BuzzerLoudness**

Ramps the buzzer from 8 to 64 over approximately one second, then silences it, every five seconds.

Panel configuration: Buzzer enabled. Some panels require a hardware solder jumper.

Learn: Buzzer register (page `0x00`, register `0x02`).

### 10.4 Curves

**SingleCurvePlotTimeBase**

Plots one curve with a runtime-adjustable time base (5 ms–1000 ms) using two panel touch buttons. Both static and real-time modes are supported through a `#define`.

Panel configuration:

- Curve control on `VP_CURVE_DATA` (buffer) or channel 0 (real-time).
- Text Display on `VP_TB_TEXT`, showing the time base.
- Two Touch Buttons on `VP_BTN_TB_UP` and `VP_BTN_TB_DOWN`, Upload enabled.

Learn: Mode switching, on-panel time-base adjustment, and the `0x84` real-time curve format.

**MultiCurvePlot**

Plots four curves in static buffer mode, each with its own VP block of 100 points.

Panel configuration: Four Curve controls bound to `0x4000`, `0x4100`, `0x4200`, and `0x4300`.

Waveforms: Sine, cosine, AM-modulated sine, and square.

Learn: Managing multiple `DWIN_Curve` instances without blocking.

**MultiCurveRealTime**

Plots the same four waveforms through the real-time `0x84` channel command.

Each sample is one 3-byte frame per channel.

Panel configuration: Four Curve controls in Real-time mode, channels 0–3.

Learn: Efficient curve updates for high sample rates.

**MultiCurveMixed**

Displays two static and two real-time curves side-by-side.

Panel configuration:

- Curves 1–2: Buffer mode, VPs `0x4000` / `0x4100`.
- Curves 3–4: Real-time mode, channels 0 / 1.

Learn: Choosing the appropriate plotting mode for each channel.

**MultiCurveDashboard**

Displays four static curves, live labels, and value-band color cues. Labels change color (green/red) according to the current channel value.

Panel configuration:

- Four Curve controls: data VPs `0x4000`–`0x4300`.
- Four Text Display controls: `0x5100`–`0x5130`.
- Color source VPs: `0x5000`–`0x5003`.
- Y-min/Y-max VPs: `0x5200`, `0x5210`, and others.

Learn: A complete dashboard pattern combining curves, live text, adaptive colors, and axis scaling.

### 10.5 Images and Video

**ShowImageById**

Displays a pre-loaded ICL image by ID.

Panel configuration: Images loaded into the panel's ICL file with known IDs.

Learn: VP `0x0084` / `0x0085` two-word command.

**StreamImage**

Procedurally generates an RGB565 test pattern (160 × 120) and streams it into an Image Display control.

Panel configuration: Image Display control on `VP_IMAGE`, configured as RGB565, 160 × 120 × 2 bytes.

Learn: Bulk RGB565 VP writes at 921600 baud.

**StreamRawImageToPanel**

Streams a raw RGB565 `.bin` file from SD into an Image Display control. This is the fastest path for pre-rendered images.

Panel configuration: Image Display control bound to `VP_IMAGE`.

SD card: `/image.bin` in big-endian RGB565 format.

Learn: SD I/O and large VP streaming.

**SDcardStreamImage**

Streams a JPEG image from SD using the JPEG streaming handshake:

1. Write `0x5AA5` to `VP_JPEG_CTRL`.
2. Write JPEG byte length to `VP_JPEG_LEN` (maximum `0xFFFF`).
3. Stream JPEG bytes from `VP_JPEG_DATA` onward.

Panel configuration: Image Display control configured for JPEG streaming with handshake VPs `0x5000`, `0x5001`, and `0x5002`.

Learn: The panel's JPEG streaming protocol.

**StreamVideoFromSD**

Plays a sequence of JPEG frames (`/vid/f0000.jpg`, `f0001.jpg`, etc.) as video. Loops back to frame 0 at the end of the sequence.

Panel configuration: Same as `SDcardStreamImage`.

Learn: Frame timing, wrap-around, and baud-rate requirements for 30 fps.

**StreamFromServerESP32**

ESP32 fetches a JPEG from an HTTP server (`image.php?id=1`) and forwards it to the JPEG streaming VPs.

Hardware: ESP32 with Wi-Fi.

Server: See [PHP Server Files](#11-php-server-files).

Learn: `HTTPClient` and DWIN JPEG handshake.

**StreamFromServerTinyGSM**

Same as the ESP32 server example, but over a cellular link using TinyGSM (SIM800, SIM7000, etc.).

Hardware: ESP32 or MEGA with a TinyGSM-supported modem.

Server: `image.php`.

Learn: Modem AT-command handling and HTTP parsing over a raw socket.

**StreamVideoFromPHPServer**

Consumes a multipart MJPEG stream from PHP (`mjpeg.php`) and forwards each JPEG frame to the panel.

Hardware: ESP32 with Wi-Fi.

Server: `mjpeg.php`, reading `frames/*.jpg` at 10 fps.

Learn: Streaming HTTP, JPEG SOI/EOI detection, and persistent connections.

**StreamCameraToDwinLcd**

ESP32-CAM captures QVGA JPEG frames and forwards them to the panel. This is a lightweight live-video path that requires no network connection.

Hardware: ESP32-CAM (AI-Thinker) and DWIN panel.

Learn: `esp32-camera` integration, frame timing, and JPEG handshake at 921600 baud.

### 10.6 Additional Libraries by Example

| Example | Additional Library |
|---|---|
| `SDcardStreamImage`, `StreamRawImageToPanel`, `StreamVideoFromSD` | SD, SPI (bundled with IDE) |
| `StreamFromServerESP32`, `StreamVideoFromPHPServer` | WiFi, HTTPClient (ESP32) |
| `StreamFromServerTinyGSM` | TinyGSM |
| `StreamCameraToDwinLcd` | esp32-camera |

### 10.7 Complete Example List

```text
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
```

## 11. PHP Server Files

Place these files in `/var/www/html/dwin/` on a web server accessible from the ESP32 or modem.

### 11.1 image.php — Serve a JPEG by ID

```php
<?php

$id   = isset($_GET['id']) ? (int)$_GET['id'] : 1;
$file = __DIR__ . "/images/img{$id}.jpg";

if (!is_file($file)) {
    http_response_code(404);
    exit;
}

header('Content-Type: image/jpeg');
header('Content-Length: ' . filesize($file));
header('Cache-Control: no-cache');

readfile($file);
```

### 11.2 mjpeg.php — Multipart MJPEG Stream

```php
<?php

$dir      = __DIR__ . '/frames';
$boundary = 'dwinframe';

header('Content-Type: multipart/x-mixed-replace; boundary=' . $boundary);
header('Cache-Control: no-cache');
header('Connection: close');

set_time_limit(0);

while (ob_get_level() > 0) {
    @ob_end_flush();
}

@ob_implicit_flush(true);

while (true) {
    $files = glob($dir . '/*.jpg');

    if (!$files) {
        usleep(100000);
        continue;
    }

    sort($files);

    foreach ($files as $f) {
        $data = @file_get_contents($f);

        if ($data === false) {
            continue;
        }

        echo "--{$boundary}\r\n";
        echo "Content-Type: image/jpeg\r\n";
        echo "Content-Length: " . strlen($data) . "\r\n\r\n";
        echo $data . "\r\n";

        @flush();

        usleep(100000);
    }
}
```

### 11.3 upload.php — Accept a Frame via POST

```php
<?php

$dir = __DIR__ . '/frames';

if (!is_dir($dir)) {
    @mkdir($dir, 0777, true);
}

if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_FILES['frame'])) {

    $tmp = $_FILES['frame']['tmp_name'];

    if (is_uploaded_file($tmp) &&
        @exif_imagetype($tmp) === IMAGETYPE_JPEG) {

        $name = sprintf(
            '%s/f%010d.jpg',
            $dir,
            (int)round(microtime(true) * 1000)
        );

        if (move_uploaded_file($tmp, $name)) {

            $files = glob($dir . '/*.jpg');
            sort($files);

            while (count($files) > 30) {
                @unlink(array_shift($files));
            }

            echo "OK";
            exit;
        }
    }
}

http_response_code(400);
echo "Bad request";
```

### 11.4 Generate JPEG Frames from an MP4

Use FFmpeg to extract JPEG frames:

```bash
ffmpeg -i input.mp4 -vf fps=10 -q:v 5 \
/var/www/html/dwin/frames/f%06d.jpg
```

## 12. Troubleshooting

### Panel Does Not Respond

- **Baud mismatch:** Confirm the panel UART2 baud rate in System Para matches `DWIN_BAUD`.
- **TX/RX not crossed:** Swap TX and RX connections.
- **No common GND:** Connect panel GND to Arduino GND.
- **CRC mismatch:** Enable `dwin.setCRC(true)` if the panel requires CRC, or disable CRC in DGUS Tool.
- **Wrong UART:** Some panels use UART4 for Modbus and UART2/3 for DGUS.
- **ESP32 pin conflict:** Pass RX/TX pins explicitly to `Serial2.begin()`.

### Touch Events Never Fire

- Confirm the touch control's VP is marked **Upload** in DGUS Tool.
- Ensure `dwin.process()` is called from `loop()`.
- Confirm the panel and MCU use the same baud rate.
- Verify that the VP in the sketch matches the touch control's variable pointer.

### Curves Stay Flat

- **Incorrect `0x84` payload:** It must contain three bytes: `{channel, valueHigh, valueLow}`.
- **Wrong panel mode:** A curve in Buffer mode requires `writeVP()` or `DWIN_Curve`; a curve in Real-time mode requires `0x84`.
- **Y range not set:** Configure the range in DGUS Tool or call `curveSetRange()`.

### JPEG Stream Shows Garbage or Nothing

- Confirm the handshake VP block is configured for JPEG streaming in DGUS Tool.
- The JPEG length must be measured in bytes, not words, and must not exceed `0xFFFF`.
- Use a baud rate of at least 921600 for demanding streaming applications.
- Verify that the JPEG begins with `FF D8` and ends with `FF D9`.

### Flash Read/Write Fails

- Flash addresses must be even and outside the GUI/OS region.
- Length must be even and greater than zero.
- Poll VP `0x0008` until its high byte clears before assuming the operation is complete.
- Flash has finite erase cycles. Avoid rewriting the same page excessively; the original guidance estimates approximately 10,000 cycles.

### LEDs Do Not Toggle from Panel Buttons

- Ensure the touch button's VP is marked **Upload**.
- Check that the VP in the sketch matches the button's variable pointer.
- Ensure `dwin.process()` is called from `loop()`.
- Check that each LED has a series resistor.

### `writeVP()` Returns `false`

The panel may not have replied with `"OK"` within 200 ms.

Try disabling acknowledgement waiting:

```cpp
dwin.setWaitForAck(false);
```

## 13. License

This library is released under the MIT License.

**Copyright © 2026 Babatunde Tsh**

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
