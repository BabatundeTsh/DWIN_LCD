
 // ===================================================
 // Author - Babatunde Tunasha
 // ===================================================


#include <DWIN_LCD.h>

/* ---------- Change to Serial1 / Serial2 / SoftwareSerial as needed -------- */
DWIN_LCD dwin(Serial1);

/* VP map - must match your DWIN project */
const uint16_t VP_TEXT        = 0x2000;
const uint16_t VP_TEXT_COLOR  = 0x3000;
const uint16_t VP_TOUCH_BTN   = 0x1000;
const uint16_t VP_CURVE_DATA  = 0x4000;
const uint16_t VP_CURVE_MIN   = 0x4100;
const uint16_t VP_CURVE_MAX   = 0x4101;

DWIN_Curve tempCurve(dwin, VP_CURVE_DATA, 100);

/* ---------- Touch callback ---------- */
void onTouch(uint16_t vp, uint16_t value) {
    if (vp == VP_TOUCH_BTN && value == 1) {
        static uint8_t idx = 0;
        const uint16_t palette[] = {
            DWIN_RED, DWIN_GREEN, DWIN_BLUE,
            DWIN_YELLOW, DWIN_CYAN, DWIN_MAGENTA, DWIN_WHITE
        };
        dwin.setTextColor(VP_TEXT_COLOR,
                          palette[idx % (sizeof(palette) / sizeof(palette[0]))]);
        idx++;
    }
}

/* ---------- Simulated sensor ---------- */
float readTemp() {
    static float phase = 0.0f;
    phase += 0.05f;
    return 25.0f + 5.0f * sinf(phase) + random(-50, 50) / 100.0f;
}

void setup() {
    Serial.begin(115200);

    Serial1.begin(9600);            /* user must start the Stream */
    dwin.begin(9600);
    dwin.setCRC(false);
    dwin.attachTouchCallback(onTouch);

    dwin.setBacklight(48);
    dwin.setPage(0);

    dwin.writeStringColored(VP_TEXT, VP_TEXT_COLOR, "DWIN Demo", DWIN_GREEN);

    dwin.curveSetRange(VP_CURVE_MIN, VP_CURVE_MAX, 20, 30);
    tempCurve.begin();
    tempCurve.setAutoRedraw(true);  /* static/buffer mode */
    /* Use setAutoRedraw(false) for real-time scroll mode */
}

void loop() {
    dwin.process();                 /* non-blocking RX parser */

    static uint32_t last = 0;
    if (millis() - last >= 200) {
        last = millis();

        float t = readTemp();
        uint16_t scaled = (uint16_t)((t - 20.0f) * 100.0f);  /* 0..1000 */
        tempCurve.push(scaled);

        char buf[16];
        snprintf(buf, sizeof(buf), "%.2f C", t);
        dwin.writeString(VP_TEXT, buf);
    }
}