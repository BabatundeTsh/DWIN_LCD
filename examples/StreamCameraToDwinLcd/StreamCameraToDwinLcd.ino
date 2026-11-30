
/*
  ===================================================
  Author - Babatunde Tunasha
  =================================================== 

Captures JPEG frames from the ESP32-CAM and forwards them to the DWIN JPEG VPs
*/

#include "esp_camera.h"
#include <WiFi.h>
#include <DWIN_LCD.h>

// AI-Thinker ESP32-CAM pin map
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22

DWIN_LCD dwin(Serial1);
const uint16_t VP_JPEG_CTRL = 0x5000;
const uint16_t VP_JPEG_LEN  = 0x5001;
const uint16_t VP_JPEG_DATA = 0x5002;

void sendJpeg(const uint8_t *jpg, size_t len) {
  dwin.writeVP(VP_JPEG_CTRL, 0x5AA5);
  dwin.writeVP(VP_JPEG_LEN, (uint16_t)(len > 0xFFFF ? 0xFFFF : len));
  uint16_t vp = VP_JPEG_DATA;
  size_t off = 0;
  while (off < len) {
    size_t chunk = (len - off > 240) ? 240 : (len - off);
    uint16_t words[120];
    uint16_t wc = (chunk + 1) / 2;
    for (uint16_t i = 0; i < wc; i++) {
      uint8_t lo = jpg[off + i * 2];
      uint8_t hi = (off + i * 2 + 1 < len) ? jpg[off + i * 2 + 1] : 0;
      words[i] = ((uint16_t)hi << 8) | lo;
    }
    dwin.writeVP(vp, words, wc);
    vp += wc; off += chunk;
  }
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(921600);
  dwin.begin(921600);
  dwin.setPage(0);

  camera_config_t cfg = {};
  cfg.ledc_channel = LEDC_CHANNEL_0;
  cfg.ledc_timer   = LEDC_TIMER_0;
  cfg.pin_d0 = Y2_GPIO_NUM; cfg.pin_d1 = Y3_GPIO_NUM;
  cfg.pin_d2 = Y4_GPIO_NUM; cfg.pin_d3 = Y5_GPIO_NUM;
  cfg.pin_d4 = Y6_GPIO_NUM; cfg.pin_d5 = Y7_GPIO_NUM;
  cfg.pin_d6 = Y8_GPIO_NUM; cfg.pin_d7 = Y9_GPIO_NUM;
  cfg.pin_xclk = XCLK_GPIO_NUM; cfg.pin_pclk = PCLK_GPIO_NUM;
  cfg.pin_vsync = VSYNC_GPIO_NUM; cfg.pin_href = HREF_GPIO_NUM;
  cfg.pin_sscb_sda = SIOD_GPIO_NUM; cfg.pin_sscb_scl = SIOC_GPIO_NUM;
  cfg.pin_pwdn = PWDN_GPIO_NUM; cfg.pin_reset = RESET_GPIO_NUM;
  cfg.xclk_freq_hz = 20000000;
  cfg.pixel_format = PIXFORMAT_JPEG;
  cfg.frame_size   = FRAMESIZE_QVGA;   // 320x240
  cfg.jpeg_quality = 12;
  cfg.fb_count     = 1;

  if (esp_camera_init(&cfg) != ESP_OK) {
    Serial.println("Camera init failed");
    while (1) delay(1000);
  }
}

void loop() {
  dwin.process();
  camera_fb_t *fb = esp_camera_fb_get();
  if (fb) {
    sendJpeg(fb->buf, fb->len);
    esp_camera_fb_return(fb);
  }
  delay(50);  // ~20 fps max
}