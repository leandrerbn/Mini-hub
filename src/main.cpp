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

// Instance of the screen 
DFRobot_ST7365P_320x480_HW_SPI screen(/*dc=*/TFT_DC, /*cs=*/TFT_CS, /*rst=*/TFT_RST, /*bl=*/TFT_BL);
// Buffer size for LVGL (480 pixels * 20 lines * 16 bits per pixel)
static uint8_t buf[480 * 20 * 2]; 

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

const char* ntpServer = "pool.ntp.org";
const char* tzParis   = "CET-1CEST,M3.5.0,M10.5.0/3"; // Central European Time (Paris, Madrid, Berlin, Rome, etc.)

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

  // Draw a simple label on the screen
  lv_obj_t* scr = lv_screen_active(); // get the LVGL screen 
  lv_obj_t* text = lv_label_create(scr); // Create a label on the LVGL screen
  lv_label_set_text(text, "Hello world !"); 
  lv_obj_center(text);

  // Connect to a WiFi networ
  Serial.print("Connecting to ");
  Serial.println(wifi_ssid);
  WiFi.begin(wifi_ssid, wifi_password);
  while (WiFi.status() != WL_CONNECTED) {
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
  // struct tm timeinfo;
  // if (!getLocalTime(&timeinfo)) {
  //   Serial.println("Failed to obtain time");
  //   return;
  // }
  // Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
  
  lv_timer_handler();
  delay(5); 
}