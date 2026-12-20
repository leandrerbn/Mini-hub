#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <time.h>
#include <DFRobot_GDL.h>
#include <lvgl.h>
#include "secrets.h"

#define TFT_DC 27
#define TFT_CS 5
#define TFT_RST 26
#define TFT_BL 25

const char* ntpServer = "pool.ntp.org";
const char* tzParis   = "CET-1CEST,M3.5.0,M10.5.0/3"; // Central European Time (Paris, Madrid, Berlin, Rome, etc.)

lv_obj_t* clockLabel;
static int lastSecond = -1;

DFRobot_ST7365P_320x480_HW_SPI screen(/*dc=*/TFT_DC, /*cs=*/TFT_CS, /*rst=*/TFT_RST, /*bl=*/TFT_BL); // Instance of the screen 
static uint8_t buf[480 * 20 * 2]; // Buffer size for LVGL (480 pixels * 20 lines * 16 bits per pixel)

uint32_t tick() {
  return millis(); 
}

void flush(lv_display_t* display, const lv_area_t* area, uint8_t* pixels) {
  uint16_t x1 = area->x1;
  uint16_t y1 = area->y1;
  uint16_t x2 = area->x2;
  uint16_t y2 = area->y2;
  
  // Draw the pixel buffer to the display
  screen.drawPIC(x1, y1, x2 - x1 + 1, y2 - y1 + 1, pixels);
  
  // Inform LVGL that flushing is done
  lv_display_flush_ready(display);
}

void updateTime(lv_timer_t* timer) {
  struct tm timeinfo;
  char buffer[9];

  if (!getLocalTime(&timeinfo, 0)) {
    return;
  }

  // Draw the time only if it changed
  if (timeinfo.tm_sec == lastSecond) {
    return;
  } else {
    lastSecond = timeinfo.tm_sec;
  }

  strftime(buffer, sizeof(buffer), "%H:%M:%S", &timeinfo);
  lv_label_set_text(clockLabel, buffer);
}

void setup() {
  Serial.begin(115200);
  screen.begin();
  screen.setRotation(1); // Set the screen rotation to landscape mode

  // Setup LVGL
  lv_init(); // Initialize LVGL
  lv_tick_set_cb(tick); // Set the tick callback 
  lv_display_t* display = lv_display_create(480, 320); // Create a LVGL display with the same resolution as the screen
  lv_display_set_buffers(display, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL); // Set the buffer for LVGL
  lv_display_set_flush_cb(display, flush);

  // Draw actual time on the screen
  lv_obj_t* scr = lv_screen_active(); // get the LVGL screen 
  
  lv_timer_create(updateTime, 250, NULL);
  clockLabel = lv_label_create(scr); 
  lv_label_set_text(clockLabel, "--:--:--");
  lv_obj_set_style_text_font(clockLabel, &lv_font_montserrat_48, 0);
  lv_obj_center(clockLabel);

  // Connect to a WiFi network
  Serial.print("Connecting to ");
  Serial.println(wifi_ssid);
  WiFi.begin(wifi_ssid, wifi_password);
  while (WiFi.status() != WL_CONNECTED) {
    lv_timer_handler();
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wifi connected.");

  // multicast DNS
  if (MDNS.begin("esp32")) {
    Serial.println("Adresse : http://esp32.local");
  }

  // Config NTP
  configTzTime(tzParis, ntpServer);
}

void loop() {
  lv_timer_handler();
  delay(5); 
}